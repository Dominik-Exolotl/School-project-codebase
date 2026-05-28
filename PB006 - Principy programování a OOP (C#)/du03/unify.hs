import qualified Data.Map as Map (Map, member, empty, (!), insert)

data Type = Int | Char | Nullable Type | Tuple [Type] | Var String deriving Show


unify :: Type -> Type -> Maybe (Map.Map String Type)
unify = unifyRec (Just Map.empty)
  where
    contains name (Var n)      = name == n
    contains name (Nullable t) = contains name t
    contains name (Tuple ts)   = any (contains name) ts
    contains name _            = False

    unifyVar name t map
      | isDefined name                   = unifyRec (Just map) (map Map.! name) t
      | isVar t && isDefined (getName t) = unifyRec (Just map) (Var name) (map Map.! (getName t))
      | not (contains name t)            = Just (Map.insert name t map)
      | otherwise                        = Nothing
      where
        isDefined name = name `Map.member` map
        isVar (Var _) = True
        isVar _       = False
        getName (Var name) = name

    unifyRec Nothing         _  _  = Nothing
    unifyRec mmap@(Just map) t1 t2 = case (t1, t2) of
      (Int,         Int        ) -> mmap
      (Char,        Char       ) -> mmap
      (Var name1,   Var name2  ) -> if name1 == name2
                                    then mmap
                                    else unifyVar name1 (Var name2) map
      (Var name,    t2         ) -> unifyVar name t2 map
      (t1,          Var name   ) -> unifyVar name t1 map
      (Nullable t1, Nullable t2) -> unifyRec mmap t1 t2
      (Tuple ts1,   Tuple ts2  ) -> if length ts1 /= length ts2
                                    then Nothing
                                    else foldl combine mmap (zip ts1 ts2)
                                    where combine mmap (t1, t2) = unifyRec mmap t1 t2
      (_          , _          ) -> Nothing

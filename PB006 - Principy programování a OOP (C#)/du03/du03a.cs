using System;
using System.Collections.Generic;

namespace pb006
{


    class Program
    {
        static void Main(string[] args)
        {
            Dictionary<string, Type> d;
            bool r;
            r = Task01.Unify(Type.Var("a"),Type.Var("a"), out d);
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Var("a"),Type.Char(),out d ); // ~>* r is true, d = {a -> char}
            Console.WriteLine(r);
            Task01.PrintDictionary(d);
            
            r = Task01.Unify(Type.Var("a"), Type.Var("b"),out d ); // ~>* r is true, d = {a -> b}
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Nullable(Type.Var("a")),Type.Var("b"), out d); // ~>* r is true, d = {b -> a?}
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Nullable(Type.Var("a")),Type.Nullable(Type.Var("b")),out d ); // ~>* r is true, d = {a -> b}
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Tuple(new Type[] {Type.Nullable(Type.Char())}), Type.Tuple(new Type[] {}),out d ); // ~>* r is false
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Tuple(new Type[] { Type.Var("a"), Type.Var("a") }),Type.Tuple(new Type[] { Type.Char(), Type.Int() }),out d ); // ~>* r is false
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Tuple(new Type[] { Type.Var("a"), Type.Var("a") }),Type.Tuple(new Type[] { Type.Var("b"), Type.Var("c") }),out d); // ~>* r is true, {a -> b, b -> c}
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Tuple(new Type[] { Type.Var("a"), Type.Var("b") }),Type.Tuple(new Type[] { Type.Var("b"), Type.Char() }),out d); // ~>* r is true, {a -> b, b -> char}
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Tuple( new Type[] { Type.Var("a"), Type.Var("a") }), Type.Tuple( new Type[] { Type.Int(), Type.Var("b") }),out d); // ~>* r is true, {a -> int, b -> int}
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Tuple( new Type[] { Type.Var("a"), Type.Var("b") }),Type.Tuple( new Type[] { Type.Var("b"), Type.Var("a") }),out d); // ~>* r is true, {a -> b}
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Tuple(new Type[] { Type.Var("c"), Type.Char() }),Type.Tuple(new Type[] { Type.Tuple(new Type[] {Type.Char(), Type.Char() }), Type.Char() }),out d); // ~>* r is true, {a -> b, b -> c}
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            r = Task01.Unify(Type.Tuple(new Type[] { Type.Var("c"), Type.Char(), Type.Tuple(new Type[] {Type.Var("b"), Type.Char() }) }),Type.Tuple(new Type[] { Type.Tuple(new Type[] {Type.Char(), Type.Char() }), Type.Char(), Type.Tuple(new Type[] {Type.Int(), Type.Char() }) }),out d); // ~>* r is true, {a -> b, b -> c}
            Console.WriteLine(r);
            Task01.PrintDictionary(d);

            List<int> list1 = new List<int>() { 1, 2, 3 };
            List<double> list2 = new List<double>() { 3.1, 5.6, 7.3 };
            List<int> res = Task02.MapInterleave(list1, (e) => e * 2, list2, (e) => (int) e);
            Console.WriteLine(string.Join(", ", res));

        }
    }

    class Task01
    {
        public static bool Unify(Type type1, Type type2, out Dictionary<string, Type> subst){
            subst = new Dictionary<string, Type>();
            return UnifyRec(type1, type2, ref subst);
        }

        public static bool UnifyRec(Type type1, Type type2, ref Dictionary<string, Type> subst)
        {
            if (((type1.TypeTag == TypeTag.Int || type1.TypeTag == TypeTag.Char) &&
                    type1.TypeTag == type2.TypeTag) || (type1.TypeTag == TypeTag.Var &&
                    type1.TypeTag == type2.TypeTag && type1.Name == type2.Name)){
                return true;
            }
            else if (type1.TypeTag == TypeTag.Var){
                return UnifyVar(type1, type2, ref subst);
            }
            else if (type2.TypeTag == TypeTag.Var){
                return UnifyVar(type2, type1, ref subst);
            }
            else if (type1.TypeTag == type2.TypeTag && type2.TypeParams.Length > 0 &&
                    !(type1.TypeParams.Length != type2.TypeParams.Length)){
                for (int i = 0; i < type1.TypeParams.Length; i++){
                    if (!UnifyRec(type1.TypeParams[i], type2.TypeParams[i], ref subst)){
                        return false;
                    }
                }
                return true;
            }
            return false;
        }

        public static bool UnifyVar(Type var, Type type, ref Dictionary<string, Type> subst)
        {
            Type varSub;
            Type typeSub;
            if (subst.TryGetValue(var.Name, out varSub)){
                return UnifyRec(varSub, type, ref subst);
            }
            else if (type.TypeTag == TypeTag.Var && subst.TryGetValue(type.Name, out typeSub)){
                return UnifyRec(var, typeSub, ref subst);
            }
            else if (type.TypeTag == TypeTag.Nullable && type.TypeParams[0].Name == var.Name){
                return false;
            }
            else{
                subst.Add(var.Name, type);
                return true;
            }
        }

        public static void PrintDictionary(Dictionary<string, Type> dict)
        {
            foreach (var pair in dict)
            {
                Console.WriteLine($"{pair.Key}: {pair.Value}");
            }
        }
    }

    class Task02
    {
        public static List<ResultT> MapInterleave<T1, T2, ResultT>(
            List<T1> list1, Func<T1, ResultT> func1,
            List<T2> list2, Func<T2, ResultT> func2)
        {
            List<ResultT> ans = new List<ResultT>();
            for (int i = 0; i < Math.Max(list1.Count, list2.Count); i++){
                if (i < list1.Count){
                    ans.Add(func1(list1[i]));
                }
                if (i < list2.Count){
                    ans.Add(func2(list2[i]));
                }
            }
            return ans;
        }
    }
}

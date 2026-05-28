using System;

namespace pb006
{
    public enum TypeTag
    {
        Int,
        Char,
        Nullable,
        Tuple,
        Var,
    }

    public class Type
    {
        public TypeTag TypeTag;
        public Type[] TypeParams;
        public string Name;

        public Type(TypeTag typeTag, Type[] typeParams = null, string name = "")
        {
            this.TypeTag = typeTag;
            this.TypeParams = typeParams ?? new Type[] { };
            this.Name = name;
        }

        public static Type Int()
        {
            return new Type(TypeTag.Int);
        }

        public static Type Char()
        {
            return new Type(TypeTag.Char);
        }

        public static Type Nullable(Type t)
        {
            return new Type(TypeTag.Nullable, new Type[] { t });
        }

        public static Type Tuple(Type[] ts)
        {
            return new Type(TypeTag.Tuple, ts);
        }

        public static Type Var(string name)
        {
            return new Type(TypeTag.Var, name: name);
        }

        public override string ToString()
        {
            switch (this.TypeTag)
            {
                case TypeTag.Int: return "int";
                case TypeTag.Char: return "char";
                case TypeTag.Nullable: return this.TypeParams[0].ToString() + "?";
                case TypeTag.Tuple: {
                    String[] subtypes = new String[this.TypeParams.Length];

                    for (int i = 0; i < this.TypeParams.Length; i++)
                    {
                        subtypes[i] = this.TypeParams[i].ToString();
                    }

                    return "(" + String.Join(", ", subtypes) + ")";
                }
                case TypeTag.Var: return this.Name;
            }

            return ""; // unreachable;
        }
    }
}
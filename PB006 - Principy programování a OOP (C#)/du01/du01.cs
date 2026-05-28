using System;

namespace pb006
{
    class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine(Task01.SquareSum(1) == false);
            Console.WriteLine(Task01.SquareSum(2) == true); // 1^2 + 1^2
            Console.WriteLine(Task01.SquareSum(19) == false);
            Console.WriteLine(Task01.SquareSum(20) == true); // 4^2 + 2^2
            Console.WriteLine(Task01.SquareSum(305) == true); // 16^2 + 7^2
            Console.WriteLine(Task01.SquareSum(1001) == false);

            
            Console.WriteLine(Task02.SelectNth("ahoj", 1) == "ahoj");
            Console.WriteLine(Task02.SelectNth("ahoj", 2) == "ao");
            Console.WriteLine(Task02.SelectNth("ahoj!", 2) == "ao!");
            Console.WriteLine(Task02.SelectNth("ahoj!", 3) == "aj");
            Console.WriteLine(Task02.SelectNth("ahoj!", 100) == "a");

            
            Console.WriteLine(Task03.Unpack("foo") == "foo");
            Console.WriteLine(Task03.Unpack("f(2,o)") == "foo");
            Console.WriteLine(Task03.Unpack("f(1,o)o") == "foo");
            Console.WriteLine(Task03.Unpack("(3,foo)") == "foofoofoo");
            Console.WriteLine(Task03.Unpack("f(2,o)ba(11,r)") == "foobarrrrrrrrrrr");
            Console.WriteLine(Task03.Unpack("foo(10,bar)baz") == "foobarbarbarbarbarbarbarbarbarbarbaz");
            Console.WriteLine(Task03.Unpack("12 times X is (12,X)") == "12 times X is XXXXXXXXXXXX");

        }
    }
    class Task01
    {
        public static bool SquareSum(int num)
        {
            for (int i = 1; i <= (int) Math.Sqrt(num); i++)
            {
                if ((num - i * i != 0) &&
                    (num - i * i == (int) Math.Sqrt(num - i * i) * (int) Math.Sqrt(num - i * i)))
                {
                    return true;
                }
            }
            return false;
        }
    }

    class Task02
    {
        public static string SelectNth(string word, int n)
        {
            string ans = "";
            for (int i = 0; i < word.Length; i += n)
            {
                ans += word[i];
            }
            return ans;
        }
    }

    class Task03
    {
        public static string Unpack(string packed)
        {
            string ans = "";
            int i = 0;
            while (i < packed.Length)
            {
                if (packed[i] == '(')
                {
                    int mul = 0;
                    int j = 1;
                    while (packed[i + j] != ',')
                    {
                        mul = mul * 10 + (((int) packed[i + j]) - 48);
                        j++;
                    }
                    i = i + j + 1;
                    for (int k = 0; k < mul; k++)
                    {
                        j = 0;
                        while (packed[i + j] != ')')
                        {
                            ans += packed[i + j];
                            j++;
                        }
                    }
                    i += j;
                }
                else
                {
                    ans += packed[i];
                }
                i++;
            }
            return ans;
        }
    }
}

using System;
using System.Runtime.CompilerServices;

namespace pb006
{
    class Program
    {
        static void Main(string[] args)
        {
            string[] s = {"a", "bc", "def"};
            Console.WriteLine(Task01.Format(contents: s) == "[a, bc, def]");
            Console.WriteLine(Task01.Format(s, start: "(", end: ")") == "(a, bc, def)");
            Console.WriteLine(Task01.Format(s, separator: "*") == "[a*bc*def]");
            Console.WriteLine(Task01.Format(s, "{", "}", " ") == "{a bc def}");

            Field[,] board = {
                {Field.White, Field.Empty, Field.Empty},
                {Field.Empty, Field.Empty, Field.Black},
                {Field.Black, Field.Black, Field.Black}
            };
            Player player;
            Console.WriteLine(Task02.Move(ref board,
                                          new Position(0, 0),
                                          new Position(2, 0),
                                          out player));
            Console.WriteLine(player == Player.White);
            Console.WriteLine(Task02.Move(ref board,
                                          new Position(0, 0),
                                          new Position(2, 1),
                                          out player) == false);
            Console.WriteLine(Task02.Move(ref board,
                                          new Position(0, 1),
                                          new Position(2, 1),
                                          out player) == false);
            Console.WriteLine(Task02.Move(ref board,
                                          new Position(2, 2),
                                          new Position(1, 2),
                                          out player) == true);
            Console.WriteLine(player == Player.Black);

            // var en = Task03.GoClockwise(Direction.East).GetEnumerator();
            // for (int i = 0; i<5; i++) {
            // en.MoveNext();
            // Console.WriteLine(en.Current);
            // }

            // char [,] maze = {
            //     {'#','#','#','#','#'},
            //     {'#',' ',' ',' ','#'},
            //     {'#',' ','#',' ','#'},
            //     {'#','*',' ',' ','#'},
            //     {'#','#','#','#','#'}
            // };
            // int sx = 1, sy = 1, charge = 10;
            // foreach (Position pos in Task03.SearchMaze(maze, new Position(sx,sy),
            //                                             Direction.East, charge)) {
            //     Console.WriteLine("({0}, {1})", pos.x, pos.y);
            // }
            // charge = 3;
            // foreach (Position pos in Task03.SearchMaze(maze, new Position(sx,sy),
            //                                             Direction.East, charge)) {
            //     Console.WriteLine("({0}, {1})", pos.x, pos.y);
            // }
            // charge = 0;
            // foreach (Position pos in Task03.SearchMaze(maze, new Position(sx,sy),
            //                                             Direction.East, charge)) {
            //     Console.WriteLine("({0}, {1})", pos.x, pos.y);
            // }
        }
    }
    class Task01
    {
        public static string Format(string[] contents,
                                    string start = "[",
                                    string end = "]",
                                    string separator = ", ")
        {
            string ans = "";
            ans += start;
            for (int i = 0; i < contents.Length; i++)
            {
                ans += contents[i];
                if (i < (contents.Length - 1))
                {
                    ans += separator;
                }
            }
            ans += end;
            return ans;
        }
    }

    class Task02
    {
        public static bool Move(ref Field[,] board,
                                Position src,
                                Position dest,
                                out Player player)
        {
            if (board[src.x, src.y] == Field.Empty ||
                !(src.x != dest.x ^ src.y != dest.y))
            {
                player = Player.Black;
                return false;
            }
            bool whiteNext = board[src.x, src.y] == Field.White ^
                             board[dest.x, dest.y] == Field.Empty;
            player = whiteNext ? Player.White : Player.Black;

            Field[,] copy = (Field[,]) board.Clone();
            copy[dest.x, dest.y] = copy[src.x, src.y];
            copy[src.x, src.y] = Field.Empty;
            board = copy;

            return true;
        }
    }

}

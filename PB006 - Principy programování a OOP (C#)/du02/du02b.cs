using System;
using System.Collections.Generic;

namespace pb006
{
    class Task03
    {
        public static IEnumerable<Direction> GoClockwise(Direction dir)
        {
            while (true)
            {
                dir = (Direction) (((int) dir + 1) % 4);
                yield return dir;
            }
        }

        public static IEnumerable<Position> SearchMaze(char[,] maze,
                                                       Position pos,
                                                       Direction innitial,
                                                       int battery)
        {
            innitial = (Direction) (((int) innitial - 1) % 4);
            var dir = GoClockwise(innitial).GetEnumerator();
            dir.MoveNext();
            yield return pos;
            while (battery > 0)
            {
                Position next = pos.Step(dir.Current);
                if (maze[next.x, next.y] == '#'){
                    dir.MoveNext();
                }
                else{
                    pos = next;
                }
                yield return pos;
                if (maze[pos.x, pos.y] == '*'){
                    yield break;
                }
                battery -= 1;
            }
        }
    }


}

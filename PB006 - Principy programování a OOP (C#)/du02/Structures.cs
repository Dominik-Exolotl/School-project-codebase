namespace pb006
{
    public struct Position
    {
        public int x;
        public int y;

        public Position(int x, int y)
        {
            this.x = x;
            this.y = y;
        }

        // vrátí pozici nacházející se jedno políčko ve směru d
        public Position Step(Direction d)
        {
            int[,] offsets = { { -1, 0 }, { 0, 1 }, { 1, 0 }, { 0, -1 } };
            Position res = new Position(this.x + offsets[(int)d, 0], this.y + offsets[(int)d, 1]);
            return res;
        }
    }

    public enum Field
    {
        White, Black, Empty
    }

    public enum Player
    {
        White, Black
    }

    public enum Direction
    {
        North, East, South, West
    }
}

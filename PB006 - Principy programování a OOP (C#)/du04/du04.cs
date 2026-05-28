using System;
using System.Collections.Generic;

namespace pb006 {

    public abstract class GameObject
    {
        public Position Position{ get; protected set; }
        private Position initialPos;
        protected char repr;
        public GameObject(Position pos)
        {
            Position = pos;
            initialPos = pos;
        }

        public virtual void Update(Dictionary<Direction, GameObject> neighbors) {
            return;
        }
        public char Repr() {
            return repr;
        }

        public bool? IsMoving() {
            return null;
        }

        public virtual void Reset() {
            Position = initialPos;
        }
    }

    public abstract class StaticObject : GameObject
    {
        public StaticObject(Position pos) : base(pos)
        {}
        public new bool? IsMoving()
        {
            return false;
        }
    }

    public class Wall : StaticObject
    {
        public Wall(Position pos) : base(pos)
        {
            repr = '#';
        }
    }

    public class Target : StaticObject
    {
        public Target(Position pos) : base(pos)
        {
            repr = '.';
        }

    }

    public class Agent : GameObject
    {
        public Direction? Direction { get; protected set; }
        private Direction? startDir;
        public Agent(Position pos, Direction? direction) : base(pos)
        {
            Direction = direction;
            repr = DirToSymbol(direction);
            startDir = direction;
        }
        public override void Reset()
        {
            base.Reset();
            Direction = startDir;
            repr = DirToSymbol(Direction);
        }

        public new bool? IsMoving()
        {
            return Direction == null ? false : true;
        }

        public override void Update(Dictionary<Direction, GameObject> neighbors)
        {
            if (Direction == null){
                return;
            }
            GameObject next = neighbors.GetValueOrDefault((Direction) Direction);
            if (next == null || next is Target){
                Position = Position.Step((Direction) Direction);
            }
            else{
                Direction = Extensions.Opposite((Direction) Direction);
                repr = DirToSymbol(Direction);
            }
        }
        
        public static char DirToSymbol(Direction? dir)
        {
            if (dir == null)
                return 'o';
            return dir.Value.ToSymbol();
        }

    }

    public class Player : Agent
    {
        public Player(Position pos) : base(pos, null) {}

        public void SetDirection(Direction? dir)
        {
            Direction = dir;
            repr = DirToSymbol(dir);
        }
    }

    public class Crate : GameObject
    {
        public Crate(Position pos) : base(pos)
        {
            repr = 'X';
        }

        public new bool? IsMoving()
        {
            return false;
        }

        public override void Update(Dictionary<Direction, GameObject> neighbors)
        {
            foreach (Direction dir in Enum.GetValues(typeof(Direction))){
                GameObject isAgent = neighbors.GetValueOrDefault(dir);
                GameObject next = neighbors.GetValueOrDefault(dir.Opposite());
                if (isAgent is Agent &&
                    ((Agent) isAgent).Direction == dir.Opposite() &&
                     (next == null || next is Target)){
                        Position = Position.Step(dir.Opposite());
                        break;
                    }
                }
        }
    }
}
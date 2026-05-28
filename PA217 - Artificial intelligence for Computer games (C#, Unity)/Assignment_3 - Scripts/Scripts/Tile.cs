using System;
using System.Collections.Generic;
using UnityEngine;
using UnityEngine.UIElements;

public class Tile : IComparable
{
    private static Maze maze;
    public Vector2Int position { get; private set; }
    public float value;
    public float pathCost;
    public bool opened { get; private set; }
    public bool closed { get; private set; }
    public Tile next;
    public Tile prev;
    public Tile enqueuedBy;

    public Tile(Vector2Int position, float value, float pathCost, bool opened, bool closed)
    {
        this.position = position;
        this.value = value;
        this.pathCost = pathCost;
        this.opened = opened;
        this.closed = closed;
    }

    public Tile(Maze maze, Vector2Int position, float value, float pathCost, bool opened, bool closed) : this(position, pathCost, value, opened, closed)
    {
        Tile.maze = maze;

    }

    public Tile(Vector2Int position, float value, float pathCost, bool opened, bool closed, Tile enqueuer) : this(position, value, pathCost, opened, closed)
    {
        enqueuedBy = enqueuer;
    }

    public static void GiveMaze(Maze maze)
    {
        Tile.maze = maze;
    }

    public bool ComparePos(object obj)
    {
        if (obj == null || obj.GetType() != GetType()) return false;
        return position == ((Tile)obj).position;
    }

    public int CompareTo(object obj)
    {
        if (obj == null || obj.GetType() != GetType()) return 1;
        return value.CompareTo((obj as Tile).value);
    }

    public void Open()
    {
        maze.SetFreeTileColor(position, Color.green);
        opened = true;
    }

    public void Close()
    {
        maze.SetFreeTileColor(position, Color.red);
        closed = true;
    }

    public void SetAsPath()
    {
        maze.SetFreeTileColor(position, Color.blue);
    }

    public List<Vector2Int> GetNeighbors()
    {
        var retVal = new List<Vector2Int>();
        for (int i = -1; i <= 1; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                if (i == 0 && j == 0) continue;
                if (!maze.IsInBoundsTile(position.x + j, position.y + i)) continue;
                if (!maze.IsValidTileOfType(new Vector2Int(position.x + j, position.y + i), MazeTileType.Free)) continue;
                if (i == 0 || j == 0 ||
                        (maze.IsValidTileOfType(new Vector2Int(position.x + j, position.y + 0), MazeTileType.Free) &&
                         maze.IsValidTileOfType(new Vector2Int(position.x + 0, position.y + i), MazeTileType.Free)))
                    retVal.Add(new Vector2Int(position.x + j, position.y + i));
            }
        }
        Debug.Log(position + " -> " + retVal.ToString());
        return retVal;
    }
}

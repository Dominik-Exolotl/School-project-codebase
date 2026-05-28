using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class AStarSolver : MonoBehaviour
{
    [SerializeField] public bool Euclidian = false;

    public List<Vector2Int> Path { get; private set; } = new List<Vector2Int>();
    private Dictionary<Vector2Int, Tile> Closed = new Dictionary<Vector2Int, Tile>();
    private AStarQueue Queue = new AStarQueue();
    public Tile Current { get; private set; }
    public bool hasCurrent { get; private set; } = false;
    public Vector2Int Goal;

    public bool done { get; private set; }

    [SerializeField] private bool useTime = true;
    [SerializeField] private float delay = 2.0f;

    [SerializeField]
    [InspectorName("Toggle to do next step")]
    private bool nextStep;

    private Coroutine pathfindingCoroutine = null;

    public bool Step()
    {
        Current = Queue.Dequeue();


        Debug.Log(Current.position + " == " + Goal);
        Debug.Log("Current queue: " + Queue.ToString());

        if (Current == null) return false;
        if (Current.position == Goal) return true;
        foreach (Vector2Int neighbor in Current.GetNeighbors())
        {
            if (Closed.ContainsKey(neighbor)) continue;
            Queue.Enqueue(new Tile(
                                neighbor,
                                Current.pathCost + 1 + (Euclidian ? ((Vector2)(neighbor - Goal)).magnitude : 0),
                                Current.pathCost + 1,
                                true,
                                false,
                                Current));
        }
        Current.Close();
        Closed.Add(Current.position, Current);
        return false;
    }

    public void GoTo(Agent agent, Vector2Int goal)
    {
        if (pathfindingCoroutine != null)
        {
            StopCoroutine(pathfindingCoroutine);
        }
        done = false;
        Path.Clear();
        Goal = goal;
        Queue = new AStarQueue();
        Tile.GiveMaze(GameManager.Instance.Maze);
        Queue.Enqueue(new Tile(
                                agent.CurrentTile,
                                (Euclidian ? ((Vector2)(agent.CurrentTile - Goal)).magnitude : 0),
                                0,
                                true,
                                false));
        pathfindingCoroutine = StartCoroutine(GoToCoroutine(agent, goal));
        /*
        Tile.GiveMaze(GameManager.Instance.Maze);

        while (Step()) { } -> fault here
        while (Current.enqueuedBy != null)
        {
            Path.Add(Current.enqueuedBy.position);
            Current = Current.enqueuedBy;
        }
        Path.Reverse();
        return Path;*/
    }

    public IEnumerator GoToCoroutine(Agent agent, Vector2Int goal)
    {

        while (!Step()) {
            if (Current == null)
            {
                break;
            }
            yield return WaitForNextStep();
        }

        Path.Add(goal);
        while (Current.enqueuedBy != null)
        {
            Path.Add(Current.enqueuedBy.position);
            Current.SetAsPath();
            Current = Current.enqueuedBy;
            Current.SetAsPath();
        }

        foreach (Vector2Int pos in Path)
        {
            Debug.Log(pos.x + ", " + pos.y);
        }

        Path.Reverse();
        done = true;
    }


    private IEnumerator WaitForNextStep()
    {
        nextStep = false;

        float elapsedTime = 0f;
        while ((useTime && elapsedTime < delay) && !nextStep )
        {
            if (nextStep)
            {
                yield break;
            }

            elapsedTime += Time.deltaTime;
            yield return null;
        }
    }

}

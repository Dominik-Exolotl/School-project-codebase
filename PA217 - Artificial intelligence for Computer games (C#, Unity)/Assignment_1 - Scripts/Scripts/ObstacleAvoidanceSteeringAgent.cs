using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using System.Linq;

public class Obstacle
{
    public Vector3 WorldCenter { get; set; }

    public float Radius { get; set; }
}

public class ObstacleAvoidanceSteeringAgent : AbstractKinematicAgent
{
#region Assignment fields
    [SerializeField]
    protected LayerMask obstacleLayer;

    [SerializeField]
    protected float destinationTolerance = 1.5f;

    [SerializeField]
    protected Transform destinationsParent;

    protected Vector3 currentDestination;

    protected Obstacle[] obstacles;

    protected Vector3[] destinationLocations;

    protected Vector3 DesiredDirection => (currentDestination - transform.position).normalized;
    #endregion
    #region My fields

    [SerializeField]
    protected float maxAcceleration = 1.0f;

    private Vector3 steerLinear = Vector3.zero;
    private float steerAngular = 0.0f;

    [SerializeField]
    private float lookAhead = 3.0f;
    [SerializeField]
    private float avoidDistance = 0.7f;

    private bool avoiding = false;
    private Vector3 avoidanceDest = Vector3.zero;
    // You can add any member fields you need

#endregion

    protected override void Start()
    {
        base.Start();

        currentDestination = transform.position;

        // It is not best practice to use LINQ in Unity but it is not a big deal in this case.
        // For the curious ones, the reason to rather avoid LINQ in Unity is bad performance & garbage collection.
        obstacles = FindObjectsByType<SphereCollider>(FindObjectsSortMode.None)
            .Where(x => obstacleLayer == (obstacleLayer | (1 << x.gameObject.layer)))
            .Select(x => new Obstacle
            {
                WorldCenter = x.transform.TransformPoint(x.center),
                Radius = x.bounds.extents.x
            })
            .ToArray();

        destinationLocations = destinationsParent.GetComponentsInChildren<Transform>()
            .Where(x => x != destinationsParent)
            .Select(x => x.position)
            .ToArray();
    }

    protected override void Update()
    {
        base.Update();
        CheckDestinationUpdate();

        if (!avoiding) ObstacleSteering();
        SeekSteering();

        Velocity = Velocity + steerLinear * Time.deltaTime;
        transform.eulerAngles = new Vector3(0, Mathf.Atan2(Velocity.x, Velocity.z) * Mathf.Rad2Deg, 0);
        if (Velocity.magnitude > maxSpeed)
        {
            Velocity = Velocity.normalized * maxSpeed;
        }

        if (avoiding && (Position - avoidanceDest).magnitude <= avoidDistance)
        {
            avoiding = false;
        }

        // TODO Task 2 Obstacle Avoidance 
        //      Information about sphere obstacles is stored in "obstacles" array.
        //      The variable "desiredDirection" holds information about the direction in which the agent wants to move.
        DrawLine(Position, DesiredDirection, Color.pink);
        
        //      Set the final velocity to "Velocity" property. The maximum speed of the agent is determined by "maxSpeed".
        
        //      Use method DrawLine, DrawRay or DrawCircle to visually debug your code. They will be visible in the scene view.
        //      You can enable them in the game view as well by enabling "Gizmos" in the top right corner of the game window.

        //      Feel free to extend the codebase. However, make sure it is easy to find your solution.
    }

    /// Check if we are at our desired destination. If we are, pick a new destination randomly.
    protected void CheckDestinationUpdate()
    {
        if(Vector3.SqrMagnitude(currentDestination - transform.position) <= destinationTolerance * destinationTolerance)
            currentDestination = destinationLocations[Random.Range(0, destinationLocations.Length)];
    }
    protected void SeekSteering()
    {
        steerLinear = (avoiding ? avoidanceDest : currentDestination) - Position; // just a note here: It's "curent", "current" with a "rr" means a stream, a flow...
        if (avoiding) DrawCircle(avoidanceDest, avoidDistance);
        DrawCircle(currentDestination, avoidDistance);
        steerLinear.Normalize();
        steerLinear = steerLinear * maxAcceleration;
    }
    protected void ObstacleSteering()
    {
        Vector3 rayVector = Velocity;
        rayVector.Normalize();
        rayVector *= lookAhead * Mathf.Pow(Velocity.magnitude / maxSpeed, 2);
        GetCollisions(rayVector);

    }

    protected void GetCollisions(Vector3 ray)
    {
        Vector3 leftNormalRay = new Vector3(-ray.z, 0, ray.x).normalized;
        Vector3 leftPos = Position + leftNormalRay * (avoidDistance / 2);
        Vector3 rightPos = Position - leftNormalRay * (avoidDistance / 2);
        float toLeft; // indicates if should go left - that is when right whisker is more in
        DrawRay(leftPos, ray);
        DrawRay(rightPos, ray);
        foreach (Obstacle obstacle in obstacles)
        {
            if ((obstacle.WorldCenter - Position).magnitude > ray.magnitude) continue;

            float leftIntersect = IntersectDist(obstacle.WorldCenter, obstacle.Radius, leftPos, ray);
            float rightIntersect = IntersectDist(obstacle.WorldCenter, obstacle.Radius, rightPos, ray);


            if (leftIntersect < 0 && rightIntersect < 0) continue;
            if (leftIntersect < 0) toLeft = 1;
            else if (rightIntersect < 0) toLeft = -1;
            else toLeft = leftIntersect - rightIntersect;

            avoiding = true;

            avoidanceDest = obstacle.WorldCenter + (leftNormalRay * (toLeft > 0 ? avoidDistance + obstacle.Radius : (-avoidDistance - obstacle.Radius)));
        }
    }


    public static float IntersectDist(Vector3 circleCenter, float radius, Vector3 rayStart, Vector3 rayDirection)
    {
        Vector3 toCenter = new Vector3(circleCenter.x - rayStart.x, 0, circleCenter.z - rayStart.z);
        Vector3 dir = new Vector3(rayDirection.x, 0, rayDirection.z).normalized;
        float projection = Vector3.Dot(toCenter, dir);
        float closestDistanceSquared = toCenter.sqrMagnitude - projection * projection;

        if (closestDistanceSquared <= radius * radius)
        {
            float distanceAlongRay = Mathf.Sqrt(radius * radius - closestDistanceSquared);
            float intersectionDistance = projection - distanceAlongRay;

            // Only return positive distances (intersections in front of the ray)
            if (intersectionDistance >= 0)
            {
                return intersectionDistance;
            }
        }

        return -1f; // No intersection or intersection behind the ray
    }

}

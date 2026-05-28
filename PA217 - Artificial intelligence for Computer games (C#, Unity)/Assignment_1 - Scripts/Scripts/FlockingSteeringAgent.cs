using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class FlockingSteeringAgent : AbstractKinematicAgent
{
    [SerializeField]
    protected float neighbourRadius = 8.0f;

    public FlockSpawner Spawner { get; set; }

    #region My fields
    private Vector3 steerLinear = Vector3.zero;
    [SerializeField] private float maxAcceleration = 0.9f;


    [SerializeField] public float sepWeight = 0.5f;
    [SerializeField] public float alignWeight = 0.3f;
    [SerializeField] public float cohesiWeight = 0.2f;
    // You can add any member fields you need here

#endregion

    protected override void Start()
    {
        base.Start();
        
        Velocity = new Vector3(Random.insideUnitSphere.x, 0.0f, Random.insideUnitSphere.y).normalized * maxSpeed;
    }

    protected override void Update()
    {
        
        base.Update();

        Vector3 sepForce = sepWeight * ComputeSeparation();
        Vector3 alignForce = alignWeight * ComputeAlignment();
        Vector3 cohesiForce = cohesiWeight * ComputeCohesion();

        steerLinear = sepForce + alignForce + cohesiForce;
        steerLinear.Normalize();
        steerLinear = steerLinear * maxAcceleration;


        Velocity = Velocity + steerLinear * Time.deltaTime;
        transform.eulerAngles = new Vector3(0, Mathf.Atan2(Velocity.x, Velocity.z) * Mathf.Rad2Deg, 0);
        if (Velocity.magnitude > maxSpeed)
        {
            Velocity = Velocity.normalized * maxSpeed;
        }

        // Whenever I try to get them to flock correctly, they get stuck on the edges
        // of the infinite area. I have no clue how to deal with this...


        // TODO Task 3 Flocking
        //      Use methods below to compute individual steering behaviors.
        //      Information about other agents is stored in "Spawner.Agents".
        //      The variable "neighbourRadius" holds the radius which should be used for neighbour detection.
        //      Set the final velocity to "Velocity" property. The maximum speed of the agent is determined by "maxSpeed".

        //      Use method DrawLine, DrawRay or DrawCircle to visually debug your code. They will be visible in the scene view.
        //      You can enable them in the game view as well by enabling "Gizmos" in the top right corner of the game window.

    }

    protected Vector3 ComputeSeparation()
    {
        Vector3 separation = Vector3.zero;
        int neighborCnt = 0;
        foreach (FlockingSteeringAgent agent in Spawner.Agents)
        {
            float distance = (agent.Position - Position).magnitude;
            if (agent == this || distance > neighbourRadius) continue;
            separation += (Position - agent.Position) / Mathf.Pow(distance, 2);
            neighborCnt++;
        }
        // TODO Task 3 Flocking – alignment
        return separation / neighborCnt; // maybe normalize here
    }

    protected Vector3 ComputeAlignment()
    {
        Vector3 velocities = Vector3.zero;
        int neighborCnt = 0;
        foreach (FlockingSteeringAgent agent in Spawner.Agents)
        {
            if (agent == this || (agent.Position - Position).magnitude > neighbourRadius) continue;
            velocities += agent.Velocity;
            neighborCnt++;
        }
        // TODO Task 3 Flocking – alignment
        return velocities / neighborCnt; // maybe normalize here
    }

    protected Vector3 ComputeCohesion()
    {
        Vector3 centerOfMass = Vector3.zero;
        int neighborCnt = 0;
        foreach (FlockingSteeringAgent agent in Spawner.Agents)
        {
            if (agent == this || (agent.Position - Position).magnitude > neighbourRadius) continue;
            centerOfMass += agent.Position;
            neighborCnt++;
        }
        // TODO Task 3 Flocking – alignment
        return (centerOfMass - Position) / neighborCnt; // maybe normalize here
    }

}

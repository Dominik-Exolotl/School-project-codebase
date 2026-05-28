using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class ArrivalKinematicAgent : AbstractKinematicAgent
{
    [SerializeField]
    protected GameObject objectToFollow;

    #region My fields

    [SerializeField] private float MaxSpeed = 10;
    [SerializeField] private float Radius = 3;
    [SerializeField] private float TimeToTarget = 0.25f;

    #endregion

    protected override void Start()
    {
        base.Start();
    }

    protected override void Update()
    {
        base.Update();


        Velocity = objectToFollow.transform.position - Position;
        if (Velocity.magnitude < Radius)
        {
            Velocity = Vector3.zero;
        }
        Velocity /= TimeToTarget;
        if (Velocity.magnitude > MaxSpeed)
        {
            Velocity.Normalize();
            Velocity *= MaxSpeed;
        }
        LookDirection.Set(0, Mathf.Atan2(Velocity.z, Velocity.x), 0);
        // TODO: Task 1 Arrival 
        //      Add your code here (the object to follow is determined by the value of "objectToFollow" variable).
        //      Set the final velocity to "Velocity" property. The maximum speed of the agent is determined by "maxSpeed".
        
        //      If you want to change the rotation of the agent, you can use, for example, "LookDirection" property.

        //      Use method DrawLine, DrawRay or DrawCircle to visually debug your code. They will be visible in the scene view.
        //      You can enable them in the game view as well by enabling "Gizmos" in the top right corner of the game window.
        DrawCircle(objectToFollow.transform.position, Radius);

        //      Feel free to extend the codebase. However, make sure it is easy to find your solution.
        
    }

}

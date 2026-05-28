using System.Collections;
using System.Collections.Generic;
using UnityEngine;

[RequireComponent(typeof(MeshRenderer))]
public abstract class AbstractKinematicAgent : MonoBehaviour
{
    protected static readonly Vector3 debugLinesOffset = new Vector3(0.0f, 0.25f, 0.0f);

    [SerializeField]
    protected Color initColor = Color.white;

    [SerializeField]
    protected float maxSpeed = 3.0f;

    [SerializeField]
    protected TrailRenderer debugTrailRenderer;

    protected MeshRenderer meshRenderer;

    private Color _color = Color.clear;
    public virtual Color Color
    {
        get => _color;
        set
        {
            _color = value;
            UpdateMaterialsColors(value);
        }
    }

    public Vector3 Position => transform.position;
    
    public virtual Vector3 Velocity { get; protected set; }

    public virtual Vector3 LookDirection
    {
        get => transform.forward;
        set => transform.forward = value;
    }

    protected virtual void Start()
    {
        meshRenderer = GetComponent<MeshRenderer>();

        if (Color == Color.clear)
        {
            Color = initColor;
        }
    }

    protected virtual void Update() { }

    protected virtual void LateUpdate()
    {
        transform.position += Velocity * Time.deltaTime;
    }
    
    public virtual void SetDebugObjectsState(bool newState)
    {
        if(!newState)
        {
            ClearTrail();
        }
        debugTrailRenderer.gameObject.SetActive(newState);
    }

    protected virtual void UpdateMaterialsColors(Color newColor)
    {
        if(meshRenderer == null)
        {
            meshRenderer = GetComponent<MeshRenderer>();
        }

        meshRenderer.material.SetColor("_BaseColor", newColor);
        debugTrailRenderer.startColor = newColor;
        debugTrailRenderer.endColor = newColor;
    }

    public void ClearTrail()
    {
        debugTrailRenderer.Clear();
    }

    public static void DrawLine(Vector3 start, Vector3 end, Color color) 
        => Debug.DrawLine(start + debugLinesOffset, end + debugLinesOffset, color);
    public static void DrawLine(Vector3 start, Vector3 end) 
        => Debug.DrawLine(start + debugLinesOffset, end + debugLinesOffset, Color.red);
    public static void DrawRay(Vector3 start, Vector3 direction, Color color) 
        => Debug.DrawRay(start + debugLinesOffset, direction, color);
    public static void DrawRay(Vector3 start, Vector3 end) 
        => Debug.DrawRay(start + debugLinesOffset, end, Color.red);
    public static void DrawCircle(Vector3 center, float radius) 
        => DrawCircle(center + debugLinesOffset, radius, Color.red);
    public static void DrawCircle(
        Vector3 center,
        float radius,
        Color color,
        float duration = 0f,
        int segments = 32)
    {
        center += debugLinesOffset;
        
        if (segments < 3)
            segments = 3;

        float angleStep = 360f / segments;
        float angle = 0f;

        Vector3 previousPoint = center + new Vector3(
            Mathf.Cos(0f),
            0f,
            Mathf.Sin(0f)) * radius;

        for (int i = 1; i <= segments; i++)
        {
            angle = angleStep * i * Mathf.Deg2Rad;

            Vector3 nextPoint = center + new Vector3(
                Mathf.Cos(angle),
                0f,
                Mathf.Sin(angle)) * radius;

            Debug.DrawLine(previousPoint, nextPoint, color, duration);

            previousPoint = nextPoint;
        }
    }
}

using UnityEngine;

public class ASNode
{
    public Vector2Int coord;
    public Vector2Int prevCoord;
    public int fCost;   // g + h
    public int gCost;   // Real cost from start to this node
    public int hCost;   // Heuristic cost
    public bool blocked;

    public ASNode() 
    { 
        coord = new Vector2Int(-1, -1);
        fCost = -1;
        gCost = int.MaxValue;
        hCost = 0;
        prevCoord = new Vector2Int(-1, -1);
        blocked = false;
    }
}

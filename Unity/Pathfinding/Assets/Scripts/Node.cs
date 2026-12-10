using UnityEngine;

public class Node
{
    public Vector2Int coord;
    public Vector2Int prevCoord;
    public int cost;
    public int heuristicCost;
    public bool blocked;

    public Node() 
    { 
        coord = new Vector2Int(-1, -1);
        cost = -1;
        heuristicCost = 0;
        prevCoord = new Vector2Int(-1, -1);
        blocked = false;
    }

    public int TotalCost()
    {
        return cost + heuristicCost;
    }
}

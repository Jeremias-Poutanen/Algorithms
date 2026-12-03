using UnityEngine;

public class Node
{
    public Vector2Int coord;
    public Vector2Int prevCoord;
    public int cost;

    public Node() 
    { 
        coord = new Vector2Int(-1, -1);
        cost = -1;
        prevCoord = new Vector2Int(-1, -1);
    }
}

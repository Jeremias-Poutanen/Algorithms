using System.Collections.Generic;
using TMPro;
using UnityEngine;

public class PathFinding : MonoBehaviour
{
    [Header("Pathfinding")]
    // Map size
    public int width = 20;
    public int height = 20;

    // Start and end coords
    public Vector2Int startCoord;
    public Vector2Int endCoord;


    [Header("Tile")]
    public GameObject tile;

    // Data for the "graph"
    private Node[,] mapGrid;

    // GameObject grid
    private GameObject[,] tiles;


    // "Queue" of seen nodes
    private List<Node> Seen = new();

    void Awake()
    {
        // This just creates the array, but DOES NOT initialize the node-objects
        mapGrid = new Node[width, height];

        tiles = new GameObject[width, height];

        // Go through the whole grid
        for(int i = 0; i < width; i++)
        {
            for(int j = 0; j < height; j++)
            {
                mapGrid[i, j] = new Node(); // NEED TO INITIALIZE EACH ELEMENT!!!
                mapGrid[i, j].coord.x = i;
                mapGrid[i, j].coord.y = j;
                mapGrid[i, j].cost = int.MaxValue; // Set the cost as "max value"
                mapGrid[i, j].prevCoord.x = -1; // Also set the "path from as undefined"
                mapGrid[i, j].prevCoord.y = -1; // for both x and y coords

                // Create the graphic representation of the grid
                // Store the gameobject in tiles-grid, set this transform as the parent
                tiles[i, j] = Instantiate(tile, new Vector3(mapGrid[i, j].coord.x, mapGrid[i, j].coord.y, 0), Quaternion.identity, transform);
            }
        }

        // Set the start coord cost to zero
        SetCost(startCoord.x, startCoord.y, 0);

        Dijkstra(); // TEMP so Visual Studio does not dim the function
    }

    private void SetCost(int i, int j, int c)
    {
        mapGrid[i, j].cost = 0;
        tiles[i, j].GetComponentInChildren<TMP_Text>().text = c.ToString();
    }

    private void Dijkstra()
    {
        // Set start node cost to zero
        // Add start node to "queue"

        // Add all other nodes to queue (with Int.MaxValue cost)

        // While the queue is not empty:
        // - get the node with min cost
        // - go through it's neighbours 
        //     - compute current cost + distance to neighbour
        //     - if smaller than neighbour's cost: set neighbour's cost and prev coord
    }

    private void UpdateTiles()
    {

    }

    void Update()
    {
        
    }
}

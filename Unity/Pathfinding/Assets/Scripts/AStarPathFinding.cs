using System.Collections.Generic;
using System.Linq;
using TMPro;
using UnityEngine;
using UnityEngine.InputSystem;

public class AStarPathFinding : MonoBehaviour
{
    [Header("Pathfinding")]
    // Map size
    public int width = 20;
    public int height = 20;

    // Start and end coords
    public Vector2Int startCoord;
    public Vector2Int endCoord;

    public bool runAStar = false;

    [Header("Tile")]
    public GameObject tile;

    // Data for the "graph"
    private ASNode[,] mapGrid;

    // GameObject grid
    private GameObject[,] tiles;

    // "Queue" of nodes
    private List<ASNode> queue = new();

    // "Queue" of visited nodes
    private List<ASNode> visited = new();

    private bool isCompleted = false;

    void Awake()
    {
        // This just creates the array, but DOES NOT initialize the node-objects
        mapGrid = new ASNode[width, height];

        tiles = new GameObject[width, height];

        // Go through the whole grid
        for (int i = 0; i < width; i++)
        {
            for (int j = 0; j < height; j++)
            {
                mapGrid[i, j] = new ASNode(); // NEED TO INITIALIZE EACH ELEMENT!!!
                mapGrid[i, j].coord.x = i;
                mapGrid[i, j].coord.y = j;
                mapGrid[i, j].gCost = int.MaxValue;
                mapGrid[i, j].hCost = GetHeuristicDistance(mapGrid[i, j].coord, endCoord); // Compute the distance to end
                mapGrid[i, j].prevCoord.x = -1; // Also set the "path from" as undefined
                mapGrid[i, j].prevCoord.y = -1; // for both x and y coords

                // Create the graphic representation of the grid
                // Store the gameobject in tiles-grid, set this transform as the parent
                tiles[i, j] = Instantiate(tile, new Vector3(mapGrid[i, j].coord.x, mapGrid[i, j].coord.y, 0), Quaternion.identity, transform);

                // Store the position also in the tile
                tiles[i, j].GetComponent<Coord>().Position.x = i;
                tiles[i, j].GetComponent<Coord>().Position.y = j;
            }
        }

        // Initialize start coord
        SetCostText(startCoord.x, startCoord.y, 0);
        SetColor(startCoord.x, startCoord.y, Color.green);

        // Initialize end coord
        SetColor(endCoord.x, endCoord.y, Color.red);
    }

    private void SetCostText(int i, int j, int c)
    {
        //mapGrid[i, j].gCost = c;
        tiles[i, j].GetComponentInChildren<TMP_Text>().text = c.ToString();
    }

    private void SetColor(int i, int j, Color color)
    {
        tiles[i, j].GetComponentInChildren<MeshRenderer>().material.color = color;
    }

    private void ColorShortestPath()
    {
        ASNode current = mapGrid[endCoord.x, endCoord.y];

        while(current.prevCoord != startCoord)
        {
            // Get the previous node from path
            current = mapGrid[current.prevCoord.x, current.prevCoord.y];
            SetColor(current.coord.x, current.coord.y, Color.yellow);
        }
    }

    private int GetNeighbourDistance(ASNode a, ASNode b)
    {
        // a and b HAVE to be neighbours for this to work!
        if(a.coord.x != b.coord.x && a.coord.y != b.coord.y)
        {
            return 14;
        }

        return 10;
    }
    private int GetHeuristicDistance(Vector2Int a, Vector2Int b)
    {
        float distX = 10f * (a.x - b.x);
        float distY = 10f * (a.y - b.y);

        return(int)Mathf.Sqrt(distX * distX + distY * distY);
    }

    private void StepAStar()
    {
        // Get the node with min cost: use g + h
        int minCost = queue.Min(x => x.fCost);
        ASNode current = queue.First(x => x.fCost== minCost);

        // Go through it's neighbours
        for (int i = current.coord.x - 1; i <= current.coord.x + 1; i++)
        {
            for (int j = current.coord.y - 1; j <= current.coord.y + 1; j++)
            {
                // Ignore if past the whole map or same as current
                if (i < 0 || i > width - 1 || j < 0 || j > height - 1 || (i == current.coord.x && j == current.coord.y))
                {
                    continue;
                }
                else
                {
                    ASNode neighbour = mapGrid[i, j];

                    if (neighbour.blocked) continue;

                    // compute current cost + distance to neighbour
                    int distance = GetNeighbourDistance(current, neighbour);
                    int totalCost = current.gCost + distance;

                    // if smaller than neighbour's cost, set neighbour's cost and prev coord
                    if(totalCost < neighbour.gCost)
                    {
                        neighbour.gCost = totalCost;
                        //SetCostText(i, j, totalCost);
                        //neighbour.fCost = neighbour.gCost + neighbour.hCost;  // Update the total (estimated) f cost
                        neighbour.prevCoord = current.coord;
                    }

                    neighbour.fCost = neighbour.gCost + neighbour.hCost;  // Update the total (estimated) f cost

                    SetCostText(neighbour.coord.x, neighbour.coord.y, neighbour.gCost);

                    Debug.Log("gCost: " + neighbour.gCost + ", hCost: " + neighbour.hCost + " = " + neighbour.fCost);

                    if(neighbour.coord != startCoord && neighbour.coord != endCoord)
                    {
                        SetColor(neighbour.coord.x, neighbour.coord.y, Color.aquamarine);
                    }

                    if(!visited.Contains(neighbour) && !queue.Contains(neighbour))
                    {
                        queue.Add(neighbour);   // Add the neighbour to the queue
                    }
                }
            }
        }

        //Remove current from queue
        queue.Remove(current);

        // Add current to visited
        visited.Add(current);
    }

    private void InitAStar()
    {
        // Init the start node
        ASNode n = mapGrid[startCoord.x, startCoord.y];
        n.gCost = 0;
        n.fCost = n.gCost + n.hCost;

        queue.Add(n);
    }

    private void UpdateTiles()
    {

    }

    void Update()
    {
        if(!runAStar && !isCompleted)
        {
            if(Mouse.current.leftButton.wasPressedThisFrame)
            {
                Vector2 mousePos = Mouse.current.position.ReadValue();

                if(Physics.Raycast(Camera.main.ScreenPointToRay(mousePos), out RaycastHit hit))
                {
                    Vector2Int pos = hit.transform.gameObject.GetComponent<Coord>().Position;

                    mapGrid[pos.x, pos.y].blocked = !mapGrid[pos.x, pos.y].blocked;

                    if(mapGrid[pos.x, pos.y].blocked)
                    {
                        SetColor(pos.x, pos.y, Color.black);
                    }
                    else if(pos != startCoord && pos != endCoord)
                    {
                        SetColor(pos.x, pos.y, Color.white);
                    }
                }
            }
        }

        if(runAStar && !isCompleted)
        {
            if(visited.Count == 0)
            {
                InitAStar();
            }

            if(!visited.Contains(mapGrid[endCoord.x, endCoord.y]))
            {
                StepAStar();

                foreach(ASNode n in visited)
                {
                    if (n.coord != startCoord && n.coord != endCoord)
                    {
                        SetColor(n.coord.x, n.coord.y, Color.lightGreen);
                    }
                }
            }
            else
            {
                isCompleted = true;
                ColorShortestPath();
            }
        }
    }
}

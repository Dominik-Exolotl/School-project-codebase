using System;
using System.Collections.Generic;
using UnityEngine;


/*
 So
    I need to balance the complexities of:
        - adding a new tile
        - updating the value and position of an existing tile
        - chopping of the head

    My options are:
        Classic binary heap priority queue
            - log n
            - n + n log n (changing the value and resorting - the structure doesn't know where the faulty tile is in the queue, so it'll have to go through the entire thing)
            - log n
        Priority queue and a set of Tiles
            - log n + 1
            - 1 + n log n
            - log n + 1
        Classic arraylist
            - n
            - 2n - find, remove, add
            - 1
        *Linkedlist
            - n
            - 2n - needless to say it will be way less on average (more akin to n)
            - 1
        LinkedList and a set (hashset) of Tiles - I'd have to define the hashset myself so that only the Tile coordinates are considered in the hashing function
            - n + 1
            - n + 1
            - 1 + 1
 */
public class AStarQueue
{
    private Tile LLHead = null;

    public void Enqueue(Tile tile)
    {
        Tile cur = LLHead;
        Tile placeBefore = null;
        while (cur != null)
        {
            if (cur.ComparePos(tile))
            {
                cur.value = tile.value;
                tile = cur;
                UpdateAndRequeue(tile);
                placeBefore = null;
                break;
            }
            if (cur.CompareTo(tile) >= 0 && placeBefore == null)
            {
                placeBefore = cur;
            }
            if (cur.next == null && placeBefore == null)
            {
                cur.next = tile;
                tile.prev = cur;
                break;
            }
            cur = cur.next;
        }
        if (placeBefore != null)
        {
            Tile previous = placeBefore.prev;
            if (previous == null)
            {
                tile.next = placeBefore;
                LLHead = tile;
            }
            else
            {
                previous.next = tile;
                tile.prev = previous;
                tile.next = placeBefore;
                placeBefore.prev = tile;
            }

        }
        if (LLHead == null)
        {
            LLHead = tile;
        }
        tile.Open();
    }

    public void UpdateAndRequeue(Tile tile)
    {
        if (tile.prev == null) return;

        Tile previous = tile.prev;
        previous.next = tile.next;
        if (tile.next != null) tile.next.prev = previous;

        while (previous != null && previous.CompareTo(tile) >= 0)
        {
            previous = previous.prev;
        }
        if (previous == null)
        {
            tile.next = LLHead;
            LLHead = tile;
            return;
        }
        tile.next = previous.next;
        tile.prev = previous;
        previous.next = tile;
        if (tile.next != null)
        {
            tile.next.prev = tile;
        }

    }

    public Tile Dequeue()
    {
        Tile retVal = LLHead;
        LLHead = retVal.next;
        return retVal;
    }

    public override string ToString()
    {
        string retVal = "";
        Tile cur = LLHead;
        while (cur != null)
        {
            retVal += cur.position.x + ":" + cur.position.y + " - " + cur.value + ", ";
            cur = cur.next;
        }
        return retVal;
    }
}

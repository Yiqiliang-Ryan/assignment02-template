/*
 * CMPUT 201 Student Submission License Version 2.0
 *
 * Copyright 2026 Yiqi Liang
 *
 * Unauthorized redistribution is forbidden under all circumstances. Use of this software without explicit authorization from the author and the CMPUT 201 Instructor is prohibited.
 *
 * This software was produced as a solution for an assignment or lab in the course CMPUT 201 - Practical Programming Methodology at the University of Alberta, Canada. This solution is confidential and remains confidential after it is submitted for grading. The course staff has the right to run plagiarism-detection tools on any code developed under this license, even beyond the duration of the course.
 *
 * Copying any part of this solution without including this copyright notice is illegal.
 *
 * If any portion of this software is included in a solution submitted for grading at an educational institution, the submitter will be subject to the plagiarism sanctions at that institution.
 *
 * This software cannot be publicly posted under any circumstances, whether by the original student or by a third party. If this software is found in any public website or public repository, the person finding it is kindly requested to immediately report, including the URL or other repository locating information, to the following email addresses:
 *
 * hktang@ualberta.ca
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assg.h"

#define INITIAL_CAPACITY 10
#define LINE_SIZE 256


// use this to save the information for each wall
typedef struct {
    int x;
    int y;
    int width;
    int height;
} Data;


// make a new node and put all the values inside it
Node* create_node(int x, int y, int g, int h, Node *parent) {
    Node *p = malloc(sizeof(Node));

    if (p == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    p->x = x;
    p->y = y;
    p->g = g;
    p->h = h;
    p->f = g + h;
    p->parent = parent;

    return p;
}


// compare two nodes to see which one should come first
bool smaller(Node *a, Node *b) {
    if (a->f < b->f) {
        return true;
    }

    if (a->f > b->f) {
        return false;
    }

    if (a->h < b->h) {
        return true;
    }

    if (a->h > b->h) {
        return false;
    }

    if (a->x < b->x) {
        return true;
    }

    if (a->x > b->x) {
        return false;
    }

    if (a->y < b->y) {
        return true;
    }

    return false;
}


// make an empty heap before adding nodes
void heap_init(MinHeap *heap) {
    heap->size = 0;
    heap->capacity = INITIAL_CAPACITY;

    heap->data = malloc(heap->capacity * sizeof(Node *));

    if (heap->data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
}


// move the node up if it should come before its parent
void heapify_up(MinHeap *heap, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (smaller(heap->data[index], heap->data[parent])) {
            Node *temp = heap->data[index];

            heap->data[index] = heap->data[parent];
            heap->data[parent] = temp;

            index = parent;
        }
        else {
            break;
        }
    }
}


// move the node down if one of its children should come before it
void heapify_down(MinHeap *heap, int index) {
    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        if (left < heap->size) {
            if (smaller(heap->data[left], heap->data[smallest])) {
                smallest = left;
            }
        }

        if (right < heap->size) {
            if (smaller(heap->data[right], heap->data[smallest])) {
                smallest = right;
            }
        }

        // if index is still the smallest, the position is already correct
        if (smallest == index) {
            break;
        }

        Node *temp = heap->data[index];

        heap->data[index] = heap->data[smallest];
        heap->data[smallest] = temp;

        index = smallest;
    }
}


// add a new node into the open list
void heap_insert(MinHeap *heap, Node *node) {
    if (node == NULL) {
        return;
    }

    // if there is no more space, make the array bigger
    if (heap->size == heap->capacity) {
        int new_capacity = heap->capacity * 2;

        Node **temp = realloc(heap->data, new_capacity * sizeof(Node *));

        if (temp == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }

        heap->data = temp;
        heap->capacity = new_capacity;
    }

    // put it at the end first
    heap->data[heap->size] = node;
    heap->size++;

    // then move it up to the right place
    heapify_up(heap, heap->size - 1);
}


// take out the node that should come first in the heap
Node* heap_extract_min(MinHeap *heap) {
    if (heap->size == 0) {
        return NULL;
    }

    // data[0] is the node with highest priority
    Node *result = heap->data[0];

    heap->size--;

    // use the last node to replace the root
    if (heap->size > 0) {
        heap->data[0] = heap->data[heap->size];

        // fix the heap again
        heapify_down(heap, 0);
    }

    return result;
}


// look for a node in open using x and y
int heap_find(const MinHeap *heap, int x, int y) {
    for (int i = 0; i < heap->size; i++) {
        if (heap->data[i]->x == x && heap->data[i]->y == y) {
            return i;
        }
    }

    return -1;
}


// change the cost when we find a shorter path to a node
void heap_decrease_key(MinHeap *heap, int index, int new_g, int new_h) {
    if (index < 0 || index >= heap->size) {
        return;
    }

    Node *p = heap->data[index];

    p->g = new_g;
    p->h = new_h;
    p->f = new_g + new_h;

    // the cost got smaller, so it may need to move up
    heapify_up(heap, index);
}


// check if open list has no nodes left
bool heap_is_empty(const MinHeap *heap) {
    if (heap->size == 0) {
        return true;
    }

    return false;
}


// free the nodes still inside open and then free the array
void heap_free(MinHeap *heap) {
    for (int i = 0; i < heap->size; i++) {
        free(heap->data[i]);
    }

    free(heap->data);

    heap->data = NULL;
    heap->size = 0;
    heap->capacity = 0;
}


// make an empty closed list
void closed_list_init(ClosedList *list) {
    list->size = 0;
    list->capacity = INITIAL_CAPACITY;

    list->data = malloc(list->capacity * sizeof(Node *));

    if (list->data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
}


// add an evaluated node into closed
void closed_list_add(ClosedList *list, Node *node) {
    if (node == NULL) {
        return;
    }

    // make the array bigger when it is full
    if (list->size == list->capacity) {
        int new_capacity = list->capacity * 2;

        Node **temp = realloc(list->data, new_capacity * sizeof(Node *));

        if (temp == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }

        list->data = temp;
        list->capacity = new_capacity;
    }

    list->data[list->size] = node;
    list->size++;
}


// check if this x and y is already in closed
bool closed_list_contains(const ClosedList *list, int x, int y) {
    for (int i = 0; i < list->size; i++) {
        if (list->data[i]->x == x && list->data[i]->y == y) {
            return true;
        }
    }

    return false;
}


// free all the nodes inside closed and then free the array
void closed_list_free(ClosedList *list) {
    for (int i = 0; i < list->size; i++) {
        free(list->data[i]);
    }

    free(list->data);

    list->data = NULL;
    list->size = 0;
    list->capacity = 0;
}


// find how far this position is from the goal
int manhattan_distance(int x1, int y1, int x2, int y2) {
    long long dx = (long long)x1 - x2;
    long long dy = (long long)y1 - y2;

    if (dx < 0) {
        dx = -dx;
    }

    if (dy < 0) {
        dy = -dy;
    }

    return (int)(dx + dy);
}


// check if this x and y is still inside our grid
bool inside_grid(int x, int y, int min_x, int min_y, int max_x, int max_y) {
    if (x < min_x || x > max_x) {
        return false;
    }

    if (y < min_y || y > max_y) {
        return false;
    }

    return true;
}


// turn x and y into one position in the blocked array
int grid_index(int x, int y, int min_x, int min_y, int width) {
    int grid_x = x - min_x;
    int grid_y = y - min_y;

    return grid_y * width + grid_x;
}


// start from goal and follow parent back to the start
// then print it in the correct direction
void print_path(Node *goal) {
    int count = 0;
    Node *p = goal;

    // count how many nodes are in the path
    while (p != NULL) {
        count++;
        p = p->parent;
    }

    Node **path = malloc(count * sizeof(Node *));

    if (path == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    p = goal;

    // save the path backward first
    for (int i = 0; i < count; i++) {
        path[i] = p;
        p = p->parent;
    }

    printf("Path:\n");

    // print it backward again so it becomes start to goal
    for (int i = count - 1; i >= 0; i--) {
        printf("(%d, %d)", path[i]->x, path[i]->y);

        if (i > 0) {
            printf(" ");
        }
    }


    free(path);
}


// check one neighbor of the current node
// if it is valid, put it into open or update it
void process_neighbor(MinHeap *open, ClosedList *closed, Node *current, int new_x, int new_y, int end_x, int end_y, int min_x, int min_y, int max_x, int max_y, int width, int *blocked) {

    // don't use a position outside the grid
    if (!inside_grid(new_x, new_y, min_x, min_y, max_x, max_y)) {
        return;
    }

    int position = grid_index(new_x, new_y, min_x, min_y, width);

    // don't walk into a wall
    if (blocked[position]) {
        return;
    }

    // if we already checked this node, ignore it
    if (closed_list_contains(closed, new_x, new_y)) {
        return;
    }

    // moving one square costs 1
    int new_g = current->g + 1;

    // see if this node is already in open
    int index = heap_find(open, new_x, new_y);

    // if it is not in open, make a new node
    if (index == -1) {
        int new_h = manhattan_distance(new_x, new_y, end_x, end_y);

        Node *new_node = create_node(new_x, new_y, new_g, new_h, current);

        heap_insert(open, new_node);
    }
    else {
        Node *existing = open->data[index];

        // if this way is shorter, change its g and parent
        if (new_g < existing->g) {
            existing->parent = current;

            heap_decrease_key(open, index, new_g, existing->h);
        }
    }
}


// read all the setup information and then run A*
int main(void) {
    char line[LINE_SIZE];

    int start_x;
    int start_y;
    int end_x;
    int end_y;


    // get the start position
    printf("Start:\n");

    if (fgets(line, LINE_SIZE, stdin) == NULL) {
        return 1;
    }

    if (sscanf(line, " ( %d , %d )", &start_x, &start_y) != 2) {
        return 1;
    }

    printf("(%d, %d)\n", start_x, start_y);


    // get the end position
    printf("End:\n");

    if (fgets(line, LINE_SIZE, stdin) == NULL) {
        return 1;
    }

    if (sscanf(line, " ( %d , %d )", &end_x, &end_y) != 2) {
        return 1;
    }

    printf("(%d, %d)\n", end_x, end_y);


    // start with space for 10 walls
    int data_capacity = INITIAL_CAPACITY;
    int data_count = 0;

    Data *walls = malloc(data_capacity * sizeof(Data));

    if (walls == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }


    // start finding the smallest rectangle for the whole grid
    int min_x = start_x;
    int max_x = start_x;
    int min_y = start_y;
    int max_y = start_y;

    if (end_x < min_x) {
        min_x = end_x;
    }

    if (end_x > max_x) {
        max_x = end_x;
    }

    if (end_y < min_y) {
        min_y = end_y;
    }

    if (end_y > max_y) {
        max_y = end_y;
    }


    // read every wall until done
    printf("Walls:\n");

    while (fgets(line, LINE_SIZE, stdin) != NULL) {
        if (strncmp(line, "done", 4) == 0) {
            printf("done\n");
            break;
        }

        int wall_x;
        int wall_y;
        int wall_width;
        int wall_height;

        if (sscanf(line, " ( %d , %d ) , %d , %d", &wall_x, &wall_y, &wall_width, &wall_height) == 4) {
            printf("(%d, %d), %d, %d\n", wall_x, wall_y, wall_width, wall_height);

            // make the wall array bigger if it is full
            if (data_count == data_capacity) {
                int new_capacity = data_capacity * 2;

                Data *temp = realloc(walls, new_capacity * sizeof(Data));

                if (temp == NULL) {
                    free(walls);
                    fprintf(stderr, "Memory allocation failed\n");
                    exit(EXIT_FAILURE);
                }

                walls = temp;
                data_capacity = new_capacity;
            }

            // save this wall
            walls[data_count].x = wall_x;
            walls[data_count].y = wall_y;
            walls[data_count].width = wall_width;
            walls[data_count].height = wall_height;

            data_count++;


            // find the top right part of this wall
            long long wall_max_x = (long long)wall_x + wall_width - 1;
            long long wall_max_y = (long long)wall_y + wall_height - 1;


            // update the grid size if this wall goes outside the old range
            if (wall_x < min_x) {
                min_x = wall_x;
            }

            if (wall_y < min_y) {
                min_y = wall_y;
            }

            if (wall_max_x > max_x) {
                max_x = (int)wall_max_x;
            }

            if (wall_max_y > max_y) {
                max_y = (int)wall_max_y;
            }
        }
    }


    // get the width and height of the whole grid
    int width = max_x - min_x + 1;
    int height = max_y - min_y + 1;

    printf("SW Corner:\n");
    printf("(%d, %d), %d, %d\n", min_x, min_y, width, height);


    // blocked array tells us which squares are walls
    int total_cells = width * height;

    int *blocked = malloc(total_cells * sizeof(int));

    if (blocked == NULL) {
        free(walls);
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }


    // start with every square open
    for (int i = 0; i < total_cells; i++) {
        blocked[i] = 0;
    }


    // go through every wall and mark its squares as blocked
    for (int i = 0; i < data_count; i++) {
        for (int dx = 0; dx < walls[i].width; dx++) {
            for (int dy = 0; dy < walls[i].height; dy++) {

                int x = walls[i].x + dx;
                int y = walls[i].y + dy;

                int position = grid_index(x, y, min_x, min_y, width);

                blocked[position] = 1;
            }
        }
    }


    // we already copied all wall positions into blocked
    free(walls);


    // make open and closed
    MinHeap open;
    ClosedList closed;

    heap_init(&open);
    closed_list_init(&closed);


    // calculate h for the start node
    int start_h = manhattan_distance(start_x, start_y, end_x, end_y);

    // start has g = 0 because we haven't moved yet
    Node *start = create_node(start_x, start_y, 0, start_h, NULL);

    heap_insert(&open, start);


    printf("Start Search:\n");

    Node *goal = NULL;


    // keep searching until open becomes empty
    while (!heap_is_empty(&open)) {

        // take the best node from open
        Node *current = heap_extract_min(&open);

        // this node has now been checked
        closed_list_add(&closed, current);

        printf("(%d, %d)\n", current->x, current->y);


        // if this is the end, we are finished
        if (current->x == end_x && current->y == end_y) {
            printf("G\n");

            goal = current;

            break;
        }


        // check neighbors in the order the assignment asks for
        // left
        process_neighbor(&open, &closed, current, current->x - 1, current->y, end_x, end_y, min_x, min_y, max_x, max_y, width, blocked);

        // right
        process_neighbor(&open, &closed, current, current->x + 1, current->y, end_x, end_y, min_x, min_y, max_x, max_y, width, blocked);

        // top
        process_neighbor(&open, &closed, current, current->x, current->y + 1, end_x, end_y, min_x, min_y, max_x, max_y, width, blocked);

        // bottom
        process_neighbor(&open, &closed, current, current->x, current->y - 1, end_x, end_y, min_x, min_y, max_x, max_y, width, blocked);


        // if nothing is left to check, there is no path
        if (heap_is_empty(&open)) {
            printf("F\n");
            break;
        }

        printf("P\n");
    }


    // only print a path if we actually found the goal
    if (goal != NULL) {
        print_path(goal);
    }


    // free everything we malloc/realloc before ending
    free(blocked);

    heap_free(&open);
    closed_list_free(&closed);

    return 0;
}
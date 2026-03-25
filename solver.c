// ***
// *** You MUST modify this file
// ***
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include "solver.h"
#include "path.h"
#include "mazehelper.h"
#include "maze.h"

char * solveMaze(Maze * m) {
        char * retval = malloc(sizeof(char) * ((m->width * m->height) + 1));
        MazePos mp = {.xpos = m->start.xpos, .ypos = m->start.ypos};
        if (!depthFirstSolve(m, mp, retval, 0)) {
                free(retval);
                return NULL;
        } else {
                printf("Solution found: %s\n", retval);
        }
        return retval;
}

bool depthFirstSolve(Maze * m, MazePos curpos, char * path, int step) {
        if (curpos.xpos < 0 || curpos.xpos >= m->width || curpos.ypos < 0 || curpos.ypos >= m->height) {
                return false;
        }
        if (m->maze[curpos.ypos][curpos.xpos].type == WALL) {
                return false;
        }
        if (m->maze[curpos.ypos][curpos.xpos].visited) {
                return false;
        }
        if (m->maze[curpos.ypos][curpos.xpos].type == END) {
                path[step] = '\0';
                return true;
        }
        m->maze[curpos.ypos][curpos.xpos].visited = true;
        MazePos next = {.xpos = curpos.xpos, .ypos = curpos.ypos - 1};
        path[step] = 'N';
        if (depthFirstSolve(m, next, path, step + 1)) {
                return true;
        }
        next.xpos = curpos.xpos + 1;
        next.ypos = curpos.ypos;
        path[step] = 'E';
        if (depthFirstSolve(m, next, path, step + 1)) {
                return true;
        }
        next.xpos = curpos.xpos;
        next.ypos = curpos.ypos + 1;
        path[step] = 'S';
        if (depthFirstSolve(m, next, path, step + 1)) {
                return true;
        }
        next.xpos = curpos.xpos - 1;
        next.ypos = curpos.ypos;
        path[step] = 'W';
        if (depthFirstSolve(m, next, path, step + 1)) {
                return true;
        }
        m->maze[curpos.ypos][curpos.xpos].visited = false;
        return false;
}

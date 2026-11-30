#pragma once

#include <vector>
#include <cstdlib>

#include "Hex_Environement.h"
#include "UnionFind.h"


struct Move {
    int row;
    int col;

    Move() {
        row = 0;
        col = 0;
    }

    Move(int row, int col) {
        this->row = row;
        this->col = col;
    }
};


struct Board {
    int size;
    std::vector<char> cells;
    char currentPlayer = 'X';

    UnionFind groups;

    int leftBorder;
    int rightBorder;
    int topBorder;
    int bottomBorder;

    Board(int size = 10) : groups(size * size + 4) {
        this->size = size;
        cells.assign(size * size, '-');
        leftBorder = size * size;
        rightBorder = size * size + 1;
        topBorder = size * size + 2;
        bottomBorder = size * size + 3;
    }

    bool isInsideBoard(int row, int column) const {
        if (row < 0 || row >= size) {
            return false;
        }
        if (column < 0 || column >= size) {
            return false;
        }
        return true;
    }

    char get(int row, int column) const {
        return cells[row * size + column];
    }

    int getAdjacentCells(int row, int column, Move adjacentCells[6]) const {
        int rowOffsets[6] = {-1, -1, 0, 0, 1, 1};
        int columnOffsets[6] = {0, 1, -1, 1, -1, 0};

        int count = 0;
        for (int i = 0; i < 6; i++) {
            int newRow = row + rowOffsets[i];
            int newColumn = column + columnOffsets[i];
            if (isInsideBoard(newRow, newColumn)) {
                adjacentCells[count] = Move(newRow, newColumn);
                count++;
            }
        }
        return count;
    }

    void connectToNeighbors(int row, int column) {
        int index = row * size + column;
        char player = cells[index];

        Move neighbors[6];
        int count = getAdjacentCells(row, column, neighbors);
        for (int i = 0; i < count; i++) {
            int neighborRow = neighbors[i].row;
            int neighborColumn = neighbors[i].col;
            if (get(neighborRow, neighborColumn) == player) {
                groups.connect(index, neighborRow * size + neighborColumn);
            }
        }
    }

    void connectToBorders(int row, int column) {
        int index = row * size + column;
        char player = cells[index];

        if (player == 'X') {
            if (column == 0) {
                groups.connect(index, leftBorder);
            }
            if (column == size - 1) {
                groups.connect(index, rightBorder);
            }
        } else {
            if (row == 0) {
                groups.connect(index, topBorder);
            }
            if (row == size - 1) {
                groups.connect(index, bottomBorder);
            }
        }
    }

    void addStone(int row, int column) {
        connectToNeighbors(row, column);
        connectToBorders(row, column);
    }

    bool hasWon(char player) {
        if (player == 'X') {
            return groups.areConnected(leftBorder, rightBorder);
        }
        return groups.areConnected(topBorder, bottomBorder);
    }

    // pose un pion puis change de joueur
    void play(int row, int column) {
        cells[row * size + column] = currentPlayer;
        addStone(row, column);
        if (currentPlayer == 'X') {
            currentPlayer = 'O';
        } else {
            currentPlayer = 'X';
        }
    }

    void copyCellsFrom(const Hex_Environement& hex) {
        for (int row = 0; row < size; row++) {
            for (int column = 0; column < size; column++) {
                cells[row * size + column] = hex.get(row, column);
            }
        }
    }

    void buildGroups() {
        groups.reset(size * size + 4);
        for (int row = 0; row < size; row++) {
            for (int column = 0; column < size; column++) {
                if (get(row, column) != '-') {
                    addStone(row, column);
                }
            }
        }
    }

    // remet le plateau comme la partie en cours
    void rebuildFrom(const Hex_Environement& hex) {
        copyCellsFrom(hex);
        buildGroups();
        currentPlayer = hex.getPlayer();
    }

    std::vector<Move> getEmptyCells() const {
        std::vector<Move> emptyCells;
        for (int row = 0; row < size; row++) {
            for (int column = 0; column < size; column++) {
                if (get(row, column) == '-') {
                    emptyCells.push_back(Move(row, column));
                }
            }
        }
        return emptyCells;
    }

    void shuffleCells(std::vector<Move>& moves) const {
        for (int i = (int)moves.size() - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            Move temp = moves[i];
            moves[i] = moves[j];
            moves[j] = temp;
        }
    }

    char getWinner() {
        if (hasWon('X')) {
            return 'X';
        }
        if (hasWon('O')) {
            return 'O';
        }
        return '-';
    }

    // joue au hasard jusqu'a la fin et donne le gagnant
    char playout() {
        char winner = getWinner();
        if (winner != '-') {
            return winner;
        }

        std::vector<Move> emptyCells = getEmptyCells();
        shuffleCells(emptyCells);

        for (int i = 0; i < (int)emptyCells.size(); i++) {
            char player = currentPlayer;
            play(emptyCells[i].row, emptyCells[i].col);
            if (hasWon(player)) {
                return player;
            }
        }
        return '?';
    }
};

#pragma once

#include <vector>
#include <cmath>

#include "Board.h"


struct Node {
    int row;
    int col;
    char player;
    Node* parent;
    std::vector<Node*> children;
    std::vector<Move> movesToTry;
    int wins;
    int visits;

    Node(int row, int col, char player, Node* parent, const Board& position) {
        this->row = row;
        this->col = col;
        this->player = player;
        this->parent = parent;
        wins = 0;
        visits = 0;
        movesToTry = position.getEmptyCells();
        position.shuffleCells(movesToTry);
    }

    ~Node() {
        for (int i = 0; i < (int)children.size(); i++) {
            delete children[i];
        }
    }

    // on ne copie jamais un noeud
    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;

    double uctScore(double explorationWeight) const {
        double exploitation = (double)wins / visits;
        double exploration = explorationWeight * sqrt(log((double)parent->visits) / visits);
        return exploitation + exploration;
    }

    Node* bestChild(double explorationWeight) const {
        Node* best = NULL;
        double bestScore = -1;
        for (int i = 0; i < (int)children.size(); i++) {
            double score = children[i]->uctScore(explorationWeight);
            if (score > bestScore) {
                bestScore = score;
                best = children[i];
            }
        }
        return best;
    }

    // essaie un nouveau coup et cree son enfant
    Node* addChild(Board& position) {
        Move move = movesToTry.back();
        movesToTry.pop_back();

        char mover = position.currentPlayer;
        position.play(move.row, move.col);

        Node* child = new Node(move.row, move.col, mover, this, position);
        children.push_back(child);
        return child;
    }

    // ajoute une visite, et une victoire si c'est le joueur gagnant
    void update(char winner) {
        visits++;
        if (player == winner) {
            wins++;
        }
    }

    Node* mostVisitedChild() const {
        Node* best = children[0];
        for (int i = 0; i < (int)children.size(); i++) {
            if (children[i]->visits > best->visits) {
                best = children[i];
            }
        }
        return best;
    }
};

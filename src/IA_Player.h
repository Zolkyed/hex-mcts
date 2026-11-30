#pragma once

#include <tuple>
#include <vector>
#include <cassert>
#include <chrono>

#include "Hex_Environement.h"
#include "Board.h"
#include "Node.h"


using Clock = std::chrono::steady_clock;


class IA_Player : public Player_Interface {
    Board board;
    int thinkingTimeMs;
    double explorationWeight;
public:
    IA_Player(char player, unsigned int taille = 10, int thinkingTimeMs = 1500, double explorationWeight = 0.7)
        : board(taille) {
        assert(player == 'X' || player == 'O');
        this->thinkingTimeMs = thinkingTimeMs;
        this->explorationWeight = explorationWeight;
    }

    // l'adversaire a joue, on note son coup
    void otherPlayerMove(int row, int col) override {
        board.play(row, col);
    }

    std::tuple<int, int> getMove(Hex_Environement& hex) override {
        board.rebuildFrom(hex);
        Move best = findBestMove();
        board.play(best.row, best.col);
        return std::make_tuple(best.row, best.col);
    }

private:
    char otherPlayer(char player) const {
        if (player == 'X') {
            return 'O';
        }
        return 'X';
    }

    // fait mcts jusqu'a la fin du chronometre et retourne le meilleur coup
    Move findBestMove() const {
        Node root(-1, -1, otherPlayer(board.currentPlayer), NULL, board);

        Clock::time_point deadline = Clock::now() + std::chrono::milliseconds(thinkingTimeMs);
        do {
            runOneIteration(root);
        } while (Clock::now() < deadline);

        Node* best = root.mostVisitedChild();
        return Move(best->row, best->col);
    }

    // descend dans l'arbre tant qu'on peut
    Node* select(Node* node, Board& position) const {
        while (node->movesToTry.empty() && !node->children.empty()) {
            node = node->bestChild(explorationWeight);
            position.play(node->row, node->col);
        }
        return node;
    }

    // ajoute un nouveau coup si la partie n'est pas finie
    Node* expand(Node* node, Board& position) const {
        if (!node->movesToTry.empty() && !position.hasWon(node->player)) {
            return node->addChild(position);
        }
        return node;
    }

    // remonte jusqu'a la racine en mettant a jour
    void backpropagate(Node* node, char winner) const {
        Node* current = node;
        while (current != NULL) {
            current->update(winner);
            current = current->parent;
        }
    }

    // un tour de mcts
    void runOneIteration(Node& root) const {
        Board position = board;

        Node* node = select(&root, position);
        node = expand(node, position);
        char winner = position.playout();
        backpropagate(node, winner);
    }
};

#pragma once
#include <iostream>
#include <chrono>
#include <math.h>
#include <Windows.h> // !

#include "Board.h"
#include "Window.h"
#include "Input.h"
#include "Pieces/Piece.h"
#include "MoveGetter.h"
#include "Draw.h"
#include "Check.h"
#include "Utils.h"

class Game
{
private:
	Board board;
	Window window;
	bool currentPlayer;
	bool checkBool;

	Piece* kings[2];

	void retrieveKing(const int& player);
	void initBlockingPieces();
	void initMoveVecs();

	void rookMovementCastling(const Draw& move);
	void pawnPromotion(const Position& position);

	void reset(const std::string& message, const Board& board);

	bool isValidMove(const Draw& move);
	int ownCheck(const Draw& move);
	void specialMove(const Draw& move);
	void isCheckM8By(const int& opponent);
	void isDraw();

	void updateBlockedPieces(const Draw& move, const PositionVec& previouslyBlockedPieces);

	void switchPlayer();

	// WIP
	void displayPieceMaps();
	void displayMoveVecs();
public:
	Game(Board& board, const Window& window);
	void play();
};
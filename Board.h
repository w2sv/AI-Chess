#pragma once
#include <vector>
#include <iostream>
#include <stdlib.h>
#include <windows.h>
#include <utility>
#include <assert.h>
#include <map>

#include "Square.h"
#include "Pieces/Piece.h"
#include "Position.h"
#include "Draw.h"

typedef std::map<Piece*, Position> PieceMap;
typedef std::pair<Piece*, Position> PieceMapElement;

class Board
{
private:
	Square board[8][8];
	HANDLE hConsole;

	void setBoard();
	void setPieceMaps();

public:
	PieceMap pieceMaps[2];

	Board();
	// Board(const Board& object);
	~Board();

	void movePiece(const Draw& move);

	// OVERLOADS
	Board operator=(const Board& object);

	Piece* operator[](const Position& position) const;
	Piece*& operator[](const Position& position);

	// WIP
	bool operator==(const Board& object) const;

	// POSITION GETTER HELPERS
	static bool on(const int& i, const int& j);
	static bool on(const Position& position);

	bool isOpponent(const bool& player, const Piece* targetPiece) const;
	bool isOpponent(const Piece* piece, const Piece* targetPiece) const;
	bool isValidDestination(const Position& dest, const int& player) const;

	int isOwnPiece(const bool& player, const Position& position) const;
	
	// DISPLAY
	void displayEdge() const;
	void display() const;
	void print() const;
};
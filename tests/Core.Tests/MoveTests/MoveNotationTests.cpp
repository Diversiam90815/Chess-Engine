/*
  ==============================================================================
	Module:			Move Notation Tests
	Description:    Testing the MoveNotation class for Standard Algebraic Notation generation
  ==============================================================================
*/

#include <gtest/gtest.h>

#include "Notation/MoveNotation.h"
#include "GameEngine.h"

namespace MoveTests
{

class MoveNotationTests : public ::testing::Test
{
protected:
	Chessboard	 mBoard;
	MoveNotation mNotation;

	void		 SetUp() override { mBoard.init(); }
};


//=============================================================================
// PAWN MOVE NOTATION TESTS
//=============================================================================

TEST_F(MoveNotationTests, SimplePawnDoublePush)
{
	constexpr Move	  pawnMove(Square::e2, Square::e4, MoveFlag::DoublePawnPush);

	const std::string notation = MoveNotation::toSAN(pawnMove, mBoard, false, false);
	EXPECT_EQ(notation, "e4") << "Simple pawn move should be destination only";
}


TEST_F(MoveNotationTests, PawnSinglePush)
{
	constexpr Move	  pawnMove(Square::e2, Square::e3, MoveFlag::Quiet);

	const std::string notation = MoveNotation::toSAN(pawnMove, mBoard, false, false);
	EXPECT_EQ(notation, "e3") << "Pawn single push should be destination only";
}


TEST_F(MoveNotationTests, PawnCapture)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::e4);
	mBoard.addPiece(PieceType::BPawn, Square::d5);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  captureMove(Square::e4, Square::d5, MoveFlag::Capture);

	const std::string notation = MoveNotation::toSAN(captureMove, mBoard, false, false);
	EXPECT_EQ(notation, "exd5") << "Pawn capture should include file and x";
}


TEST_F(MoveNotationTests, PawnCaptureFromDifferentFiles)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::a4);
	mBoard.addPiece(PieceType::BPawn, Square::b5);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  captureMove(Square::a4, Square::b5, MoveFlag::Capture);

	const std::string notation = MoveNotation::toSAN(captureMove, mBoard, false, false);
	EXPECT_EQ(notation, "axb5") << "Pawn capture from a-file should include 'a'";
}


TEST_F(MoveNotationTests, PawnPromotionToQueen)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::e7);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::a8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  promoMove(Square::e7, Square::e8, MoveFlag::QueenPromotion);

	const std::string notation = MoveNotation::toSAN(promoMove, mBoard, false, false);
	EXPECT_EQ(notation, "e8=Q") << "Promotion should include =Q";
}


TEST_F(MoveNotationTests, PawnPromotionToKnight)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::e7);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::a8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  promoMove(Square::e7, Square::e8, MoveFlag::KnightPromotion);

	const std::string notation = MoveNotation::toSAN(promoMove, mBoard, false, false);
	EXPECT_EQ(notation, "e8=N") << "Knight promotion should include =N";
}


TEST_F(MoveNotationTests, PawnPromotionToRook)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::e7);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::a8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  promoMove(Square::e7, Square::e8, MoveFlag::RookPromotion);

	const std::string notation = MoveNotation::toSAN(promoMove, mBoard, false, false);
	EXPECT_EQ(notation, "e8=R") << "Rook promotion should include =R";
}


TEST_F(MoveNotationTests, PawnPromotionToBishop)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::e7);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::a8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  promoMove(Square::e7, Square::e8, MoveFlag::BishopPromotion);

	const std::string notation = MoveNotation::toSAN(promoMove, mBoard, false, false);
	EXPECT_EQ(notation, "e8=B") << "Bishop promotion should include =B";
}


TEST_F(MoveNotationTests, PawnPromotionWithCapture)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::e7);
	mBoard.addPiece(PieceType::BRook, Square::d8);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::a8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  promoCapture(Square::e7, Square::d8, MoveFlag::QueenPromoCapture);

	const std::string notation = MoveNotation::toSAN(promoCapture, mBoard, false, false);
	EXPECT_EQ(notation, "exd8=Q") << "Promotion capture should include file, x, dest, =Q";
}


TEST_F(MoveNotationTests, EnPassantCapture)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::e5);
	mBoard.addPiece(PieceType::BPawn, Square::d5);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.setEnPassantSquare(Square::d6);
	mBoard.updateOccupancies();

	constexpr Move	  enPassant(Square::e5, Square::d6, MoveFlag::EnPassant);

	const std::string notation = MoveNotation::toSAN(enPassant, mBoard, false, false);
	EXPECT_EQ(notation, "exd6") << "En passant should be formatted as capture";
}


//=============================================================================
// PIECE MOVE NOTATION TESTS
//=============================================================================

TEST_F(MoveNotationTests, KnightMove)
{
	constexpr Move	  knightMove(Square::g1, Square::f3, MoveFlag::Quiet);

	const std::string notation = MoveNotation::toSAN(knightMove, mBoard, false, false);
	EXPECT_EQ(notation, "Nf3") << "Knight move should include N";
}


TEST_F(MoveNotationTests, BishopMove)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WBishop, Square::c1);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  bishopMove(Square::c1, Square::f4, MoveFlag::Quiet);

	const std::string notation = MoveNotation::toSAN(bishopMove, mBoard, false, false);
	EXPECT_EQ(notation, "Bf4") << "Bishop move should include B";
}


TEST_F(MoveNotationTests, RookMove)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WRook, Square::a1);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  rookMove(Square::a1, Square::a4, MoveFlag::Quiet);

	const std::string notation = MoveNotation::toSAN(rookMove, mBoard, false, false);
	EXPECT_EQ(notation, "Ra4") << "Rook move should include R";
}


TEST_F(MoveNotationTests, QueenMove)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WQueen, Square::d1);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  queenMove(Square::d1, Square::d4, MoveFlag::Quiet);

	const std::string notation = MoveNotation::toSAN(queenMove, mBoard, false, false);
	EXPECT_EQ(notation, "Qd4") << "Queen move should include Q";
}


TEST_F(MoveNotationTests, KingMove)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  kingMove(Square::e1, Square::e2, MoveFlag::Quiet);

	const std::string notation = MoveNotation::toSAN(kingMove, mBoard, false, false);
	EXPECT_EQ(notation, "Ke2") << "King move should include K";
}


//=============================================================================
// CAPTURE NOTATION TESTS
//=============================================================================

TEST_F(MoveNotationTests, KnightCapture)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WKnight, Square::f3);
	mBoard.addPiece(PieceType::BPawn, Square::e5);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  captureMove(Square::f3, Square::e5, MoveFlag::Capture);

	const std::string notation = MoveNotation::toSAN(captureMove, mBoard, false, false);
	EXPECT_EQ(notation, "Nxe5") << "Knight capture should include Nx";
}


TEST_F(MoveNotationTests, BishopCapture)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WBishop, Square::c4);
	mBoard.addPiece(PieceType::BPawn, Square::f7);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  captureMove(Square::c4, Square::f7, MoveFlag::Capture);

	const std::string notation = MoveNotation::toSAN(captureMove, mBoard, false, false);
	EXPECT_EQ(notation, "Bxf7") << "Bishop capture should include Bx";
}


TEST_F(MoveNotationTests, RookCapture)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WRook, Square::a1);
	mBoard.addPiece(PieceType::BRook, Square::a8);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::h8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  captureMove(Square::a1, Square::a8, MoveFlag::Capture);

	const std::string notation = MoveNotation::toSAN(captureMove, mBoard, false, false);
	EXPECT_EQ(notation, "Rxa8") << "Rook capture should include Rx";
}


TEST_F(MoveNotationTests, QueenCapture)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WQueen, Square::d1);
	mBoard.addPiece(PieceType::BPawn, Square::d7);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::h8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  captureMove(Square::d1, Square::d7, MoveFlag::Capture);

	const std::string notation = MoveNotation::toSAN(captureMove, mBoard, false, false);
	EXPECT_EQ(notation, "Qxd7") << "Queen capture should include Qx";
}


TEST_F(MoveNotationTests, KingCapture)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WKing, Square::e4);
	mBoard.addPiece(PieceType::BPawn, Square::e5);
	mBoard.addPiece(PieceType::BKing, Square::h8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  captureMove(Square::e4, Square::e5, MoveFlag::Capture);

	const std::string notation = MoveNotation::toSAN(captureMove, mBoard, false, false);
	EXPECT_EQ(notation, "Kxe5") << "King capture should include Kx";
}


//=============================================================================
// CASTLING NOTATION TESTS
//=============================================================================

TEST_F(MoveNotationTests, KingsideCastling)
{
	constexpr Move	  castleMove(Square::e1, Square::g1, MoveFlag::KingCastle);

	const std::string notation = MoveNotation::toSAN(castleMove, mBoard, false, false);
	EXPECT_EQ(notation, "O-O") << "Kingside castling should be O-O";
}


TEST_F(MoveNotationTests, QueensideCastling)
{
	constexpr Move	  castleMove(Square::e1, Square::c1, MoveFlag::QueenCastle);

	const std::string notation = MoveNotation::toSAN(castleMove, mBoard, false, false);
	EXPECT_EQ(notation, "O-O-O") << "Queenside castling should be O-O-O";
}


TEST_F(MoveNotationTests, BlackKingsideCastling)
{
	mBoard.flipSide();
	constexpr Move	  castleMove(Square::e8, Square::g8, MoveFlag::KingCastle);

	const std::string notation = MoveNotation::toSAN(castleMove, mBoard, false, false);
	EXPECT_EQ(notation, "O-O") << "Black kingside castling should be O-O";
}


TEST_F(MoveNotationTests, BlackQueensideCastling)
{
	mBoard.flipSide();
	constexpr Move	  castleMove(Square::e8, Square::c8, MoveFlag::QueenCastle);

	const std::string notation = MoveNotation::toSAN(castleMove, mBoard, false, false);
	EXPECT_EQ(notation, "O-O-O") << "Black queenside castling should be O-O-O";
}


//=============================================================================
// CHECK AND CHECKMATE NOTATION TESTS
//=============================================================================

TEST_F(MoveNotationTests, MoveWithCheck)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WQueen, Square::d1);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::d8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  checkMove(Square::d1, Square::d7, MoveFlag::Quiet);

	const std::string notation = MoveNotation::toSAN(checkMove, mBoard, true, false);
	EXPECT_EQ(notation, "Qd7+") << "Move giving check should end with +";
}


TEST_F(MoveNotationTests, MoveWithCheckmate)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WQueen, Square::h5);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.addPiece(PieceType::BPawn, Square::f7);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  checkmateMove(Square::h5, Square::f7, MoveFlag::Capture);

	const std::string notation = MoveNotation::toSAN(checkmateMove, mBoard, false, true);
	EXPECT_EQ(notation, "Qxf7#") << "Move giving checkmate should end with #";
}


TEST_F(MoveNotationTests, PawnMoveWithCheck)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::d6);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  pawnCheck(Square::d6, Square::d7, MoveFlag::Quiet);

	const std::string notation = MoveNotation::toSAN(pawnCheck, mBoard, true, false);
	EXPECT_EQ(notation, "d7+") << "Pawn move giving check should end with +";
}


TEST_F(MoveNotationTests, CaptureWithCheckmate)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WQueen, Square::g5);
	mBoard.addPiece(PieceType::WRook, Square::h1);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::h8);
	mBoard.addPiece(PieceType::BPawn, Square::g7);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  captureCheckmate(Square::g5, Square::g7, MoveFlag::Capture);

	const std::string notation = MoveNotation::toSAN(captureCheckmate, mBoard, false, true);
	EXPECT_EQ(notation, "Qxg7#") << "Capture giving checkmate should have x and #";
}


TEST_F(MoveNotationTests, CastlingWithCheck)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::WRook, Square::h1);
	mBoard.addPiece(PieceType::BKing, Square::f8); // King on f-file, castling gives check
	mBoard.setSide(Side::White);
	mBoard.setCastlingRights(Castling::WK);
	mBoard.updateOccupancies();

	constexpr Move	  castleCheck(Square::e1, Square::g1, MoveFlag::KingCastle);

	const std::string notation = MoveNotation::toSAN(castleCheck, mBoard, true, false);
	EXPECT_EQ(notation, "O-O+") << "Castling with check should be O-O+";
}


TEST_F(MoveNotationTests, PromotionWithCheck)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::e7);
	mBoard.addPiece(PieceType::WKing, Square::a1);
	mBoard.addPiece(PieceType::BKing, Square::e6);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  promoCheck(Square::e7, Square::e8, MoveFlag::QueenPromotion);

	const std::string notation = MoveNotation::toSAN(promoCheck, mBoard, true, false);
	EXPECT_EQ(notation, "e8=Q+") << "Promotion with check should include + at end";
}


TEST_F(MoveNotationTests, PromotionWithCheckmate)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WPawn, Square::e7);
	mBoard.addPiece(PieceType::WKing, Square::a1);
	mBoard.addPiece(PieceType::BKing, Square::h8);
	mBoard.addPiece(PieceType::WRook, Square::g1);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  promoMate(Square::e7, Square::e8, MoveFlag::QueenPromotion);

	const std::string notation = MoveNotation::toSAN(promoMate, mBoard, false, true);
	EXPECT_EQ(notation, "e8=Q#") << "Promotion with checkmate should include # at end";
}


//=============================================================================
// UCI NOTATION TESTS
//=============================================================================

TEST_F(MoveNotationTests, UCISimpleMove)
{
	constexpr Move	  move(Square::e2, Square::e4, MoveFlag::DoublePawnPush);

	const std::string uci = MoveNotation::toUCI(move);
	EXPECT_EQ(uci, "e2e4") << "UCI notation should be source + destination";
}


TEST_F(MoveNotationTests, UCICapture)
{
	constexpr Move	  move(Square::e4, Square::d5, MoveFlag::Capture);

	const std::string uci = MoveNotation::toUCI(move);
	EXPECT_EQ(uci, "e4d5") << "UCI capture notation should be source + destination";
}


TEST_F(MoveNotationTests, UCIKingsideCastling)
{
	constexpr Move	  move(Square::e1, Square::g1, MoveFlag::KingCastle);

	const std::string uci = MoveNotation::toUCI(move);
	EXPECT_EQ(uci, "e1g1") << "UCI castling should be king from-to";
}


TEST_F(MoveNotationTests, UCIQueensideCastling)
{
	constexpr Move	  move(Square::e1, Square::c1, MoveFlag::QueenCastle);

	const std::string uci = MoveNotation::toUCI(move);
	EXPECT_EQ(uci, "e1c1") << "UCI queenside castling should be king from-to";
}


TEST_F(MoveNotationTests, UCIPromotionToQueen)
{
	constexpr Move	  move(Square::e7, Square::e8, MoveFlag::QueenPromotion);

	const std::string uci = MoveNotation::toUCI(move);
	EXPECT_EQ(uci, "e7e8q") << "UCI queen promotion should end with 'q'";
}


TEST_F(MoveNotationTests, UCIPromotionToRook)
{
	constexpr Move	  move(Square::e7, Square::e8, MoveFlag::RookPromotion);

	const std::string uci = MoveNotation::toUCI(move);
	EXPECT_EQ(uci, "e7e8r") << "UCI rook promotion should end with 'r'";
}


TEST_F(MoveNotationTests, UCIPromotionToBishop)
{
	constexpr Move	  move(Square::e7, Square::e8, MoveFlag::BishopPromotion);

	const std::string uci = MoveNotation::toUCI(move);
	EXPECT_EQ(uci, "e7e8b") << "UCI bishop promotion should end with 'b'";
}


TEST_F(MoveNotationTests, UCIPromotionToKnight)
{
	constexpr Move	  move(Square::e7, Square::e8, MoveFlag::KnightPromotion);

	const std::string uci = MoveNotation::toUCI(move);
	EXPECT_EQ(uci, "e7e8n") << "UCI knight promotion should end with 'n'";
}


TEST_F(MoveNotationTests, UCIPromotionCapture)
{
	constexpr Move	  move(Square::e7, Square::d8, MoveFlag::QueenPromoCapture);

	const std::string uci = MoveNotation::toUCI(move);
	EXPECT_EQ(uci, "e7d8q") << "UCI promotion capture should include 'q'";
}


TEST_F(MoveNotationTests, UCIEnPassant)
{
	constexpr Move	  move(Square::e5, Square::d6, MoveFlag::EnPassant);

	const std::string uci = MoveNotation::toUCI(move);
	EXPECT_EQ(uci, "e5d6") << "UCI en passant should be source + destination";
}


//=============================================================================
// CORNER CASES
//=============================================================================

TEST_F(MoveNotationTests, CornerSquaresA1)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WRook, Square::a8);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  rookMove(Square::a8, Square::a1, MoveFlag::Quiet);

	const std::string notation = MoveNotation::toSAN(rookMove, mBoard, false, false);
	EXPECT_EQ(notation, "Ra1");
}


TEST_F(MoveNotationTests, CornerSquaresH8)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::WRook, Square::h1);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::White);
	mBoard.updateOccupancies();

	constexpr Move	  rookMove(Square::h1, Square::h8, MoveFlag::Quiet);

	const std::string notation = MoveNotation::toSAN(rookMove, mBoard, false, false);
	EXPECT_EQ(notation, "Rh8");
}


TEST_F(MoveNotationTests, BlackPawnCapture)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::BPawn, Square::e5);
	mBoard.addPiece(PieceType::WPawn, Square::d4);
	mBoard.addPiece(PieceType::WKing, Square::e1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::Black);
	mBoard.updateOccupancies();

	constexpr Move	  captureMove(Square::e5, Square::d4, MoveFlag::Capture);

	const std::string notation = MoveNotation::toSAN(captureMove, mBoard, false, false);
	EXPECT_EQ(notation, "exd4") << "Black pawn capture should use same format";
}


TEST_F(MoveNotationTests, BlackPawnPromotion)
{
	mBoard.clear();
	mBoard.addPiece(PieceType::BPawn, Square::e2);
	mBoard.addPiece(PieceType::WKing, Square::a1);
	mBoard.addPiece(PieceType::BKing, Square::e8);
	mBoard.setSide(Side::Black);
	mBoard.updateOccupancies();

	constexpr Move	  promoMove(Square::e2, Square::e1, MoveFlag::QueenPromotion);

	const std::string notation = MoveNotation::toSAN(promoMove, mBoard, false, false);
	EXPECT_EQ(notation, "e1=Q") << "Black pawn promotion should use same format";
}


//=============================================================================
// CHECK AND CHECKMATE SUFFIX TESTS
//=============================================================================

TEST_F(MoveNotationTests, CheckSuffix)
{
	EXPECT_EQ(MoveNotation::checkSuffix(false, false), "");
	EXPECT_EQ(MoveNotation::checkSuffix(true, false), "+");
	EXPECT_EQ(MoveNotation::checkSuffix(true, true), "#") << "Checkmate wins over check";
}


/**
 * @brief	Moves played through the engine get "+" or "#" from the position they lead to.
 */
class PlayedMoveNotationTests : public ::testing::Test
{
protected:
	GameEngine mEngine;

	void	   SetUp() override { mEngine.init(); }

	void	   setPosition(std::string_view fen) { mEngine.getBoard().parseFEN(fen); }
};


TEST_F(PlayedMoveNotationTests, QuietMove_HasNoSuffix)
{
	MoveExecutionResult result = mEngine.makeMove(Move(Square::e2, Square::e4, MoveFlag::DoublePawnPush));

	ASSERT_TRUE(result.success);
	EXPECT_EQ(result.notation, "e4");
}


TEST_F(PlayedMoveNotationTests, Check_IsMarkedWithPlus)
{
	setPosition("4k3/8/8/8/8/8/8/3QK3 w - - 0 1");

	MoveExecutionResult result = mEngine.makeMove(Move(Square::d1, Square::a4, MoveFlag::Quiet));

	ASSERT_TRUE(result.success);
	EXPECT_EQ(result.notation, "Qa4+");
}


TEST_F(PlayedMoveNotationTests, CaptureWithCheck_IsMarkedWithPlus)
{
	setPosition("4k3/8/8/1p6/8/8/8/3QK3 w - - 0 1");

	MoveExecutionResult result = mEngine.makeMove(Move(Square::d1, Square::b5, MoveFlag::Capture));

	ASSERT_TRUE(result.success);
	EXPECT_EQ(result.notation, "Qxb5+");
}


TEST_F(PlayedMoveNotationTests, CastlingWithCheck_IsMarkedWithPlus)
{
	setPosition("5k2/8/8/8/8/8/8/4K2R w K - 0 1");

	MoveExecutionResult result = mEngine.makeMove(Move(Square::e1, Square::g1, MoveFlag::KingCastle));

	ASSERT_TRUE(result.success);
	EXPECT_EQ(result.notation, "O-O+");
}


TEST_F(PlayedMoveNotationTests, BackRankMate_IsMarkedWithHash)
{
	setPosition("6k1/5ppp/8/8/8/8/8/R5K1 w - - 0 1");

	MoveExecutionResult result = mEngine.makeMove(Move(Square::a1, Square::a8, MoveFlag::Quiet));

	ASSERT_TRUE(result.success);
	EXPECT_EQ(result.notation, "Ra8#");
}


TEST_F(PlayedMoveNotationTests, FoolsMate_IsMarkedWithHash)
{
	EXPECT_EQ(mEngine.makeMove(Move(Square::f2, Square::f3, MoveFlag::Quiet)).notation, "f3");
	EXPECT_EQ(mEngine.makeMove(Move(Square::e7, Square::e5, MoveFlag::DoublePawnPush)).notation, "e5");
	EXPECT_EQ(mEngine.makeMove(Move(Square::g2, Square::g4, MoveFlag::DoublePawnPush)).notation, "g4");

	MoveExecutionResult result = mEngine.makeMove(Move(Square::d8, Square::h4, MoveFlag::Quiet));

	ASSERT_TRUE(result.success);
	EXPECT_EQ(result.notation, "Qh4#");

	// Looking for the mate tries the replies and takes them back, so the game is left as it was
	EXPECT_EQ(mEngine.getMoveHistory().size(), 4u);
	EXPECT_EQ(mEngine.getBoard().getCurrentSide(), Side::White);
	EXPECT_TRUE(mEngine.isCheckmate());
}


TEST_F(PlayedMoveNotationTests, PreviewNotation_HasNoSuffix)
{
	// Notation for a move that is not played (e.g. a list of legal moves) cannot know about check yet
	setPosition("4k3/8/8/8/8/8/8/3QK3 w - - 0 1");

	EXPECT_EQ(mEngine.getMoveNotation(Move(Square::d1, Square::a4, MoveFlag::Quiet)), "Qa4");
}

} // namespace MoveTests

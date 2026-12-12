#include <QtTest/QTest>
#include <QBuffer>

#include <pgngameentry.h>
#include <pgngamefilter.h>
#include <pgnstream.h>

class tst_PgnGameEntry: public QObject
{
	Q_OBJECT

private slots:
	void matchResult_data();
	void matchResult();
};
void tst_PgnGameEntry::matchResult_data()
{
	QTest::addColumn<QString>("gameResult");
	QTest::addColumn<PgnGameFilter::Result>("resultFilter");
	QTest::addColumn<QString>("firstPlayer");
	QTest::addColumn<bool>("isInverted");
	QTest::addColumn<bool>("expected");

	const QString firstPlayerName = "Sam";
	const QString secondPlayerName = "Bob";
	const QString whiteWinsString = "1-0";
	const QString blackWinsString = "0-1";
	const QString tieString = "1/2-1/2";
	const QString pendingGameString = "*";

	// CHATGPT: GENERATED combinations in nested switch case to check result query
	// Prompt: Given lines 195-250 in `pgngameentry.cpp` and setup above give me the combinations of situations for the PgnGameFilter cases.
	QTest::newRow("any-result")
		<< whiteWinsString << PgnGameFilter::Result::AnyResult
		<< firstPlayerName << false << true;
	QTest::newRow("either-player-wins")
		<< blackWinsString << PgnGameFilter::Result::EitherPlayerWins
		<< firstPlayerName << false << true;

	QTest::newRow("neither-player-wins")
		<< tieString << PgnGameFilter::Result::EitherPlayerWins
		<< firstPlayerName << false << false;

	QTest::newRow("white-wins")
		<< whiteWinsString << PgnGameFilter::Result::WhiteWins
		<< firstPlayerName << false << true;

	QTest::newRow("white-does-not-win")
		<< blackWinsString << PgnGameFilter::Result::WhiteWins
		<< firstPlayerName << false << false;

	QTest::newRow("black-wins")
		<< blackWinsString << PgnGameFilter::Result::BlackWins
		<< firstPlayerName << false << true;

	QTest::newRow("black-does-not-win")
		<< whiteWinsString << PgnGameFilter::Result::BlackWins
		<< firstPlayerName << false << false;

	QTest::newRow("first-player-wins-as-white")
		<< whiteWinsString << PgnGameFilter::Result::FirstPlayerWins
		<< firstPlayerName << false << true;

	QTest::newRow("first-player-wins-as-black")
		<< blackWinsString << PgnGameFilter::Result::FirstPlayerWins
		<< secondPlayerName << false << true;

	QTest::newRow("first-player-does-not-win")
		<< blackWinsString << PgnGameFilter::Result::FirstPlayerWins
		<< firstPlayerName << false << false;

	QTest::newRow("first-player-loses-as-white")
		<< blackWinsString << PgnGameFilter::Result::FirstPlayerLoses
		<< firstPlayerName << false << true;

	QTest::newRow("first-player-loses-as-black")
		<< whiteWinsString << PgnGameFilter::Result::FirstPlayerLoses
		<< secondPlayerName << false << true;

	QTest::newRow("draw")
		<< tieString << PgnGameFilter::Result::Draw
		<< firstPlayerName << false << true;

	QTest::newRow("not-draw")
		<< whiteWinsString << PgnGameFilter::Result::Draw
		<< firstPlayerName << false << false;

	QTest::newRow("unfinished")
		<< pendingGameString << PgnGameFilter::Result::Unfinished
		<< firstPlayerName << false << true;

	QTest::newRow("finished")
		<< whiteWinsString << PgnGameFilter::Result::Unfinished
		<< firstPlayerName << false << false;

	QTest::newRow("inverted-matching-result")
		<< whiteWinsString << PgnGameFilter::Result::WhiteWins
		<< firstPlayerName << true << false;

	QTest::newRow("inverted-nonmatching-result")
		<< blackWinsString << PgnGameFilter::Result::WhiteWins
		<< firstPlayerName << true << true;

	QTest::newRow("inverted-any-result")
		<< whiteWinsString << PgnGameFilter::Result::AnyResult
		<< firstPlayerName << true << true;

}
void tst_PgnGameEntry::matchResult()
{
	// Arrange
	QFETCH(QString, gameResult);
	QFETCH(PgnGameFilter::Result, resultFilter);
	QFETCH(QString, firstPlayer);
	QFETCH(bool, isInverted);
	QFETCH(bool, expected);

	QString pgn = QString(
		"[Event \"Result Filter Test\"]\n"
		"[White \"Sam\"]\n"
		"[Black \"Bob\"]\n"
		"[Result \"%1\"]\n"
		"\n"
		"1. e4 e5 %1 \n"
		).arg(gameResult);

	// Mock read data
	QBuffer buffer;
	buffer.setData(pgn.toLatin1());
	QVERIFY(buffer.open(QIODevice::ReadOnly));

	PgnStream stream(&buffer);

	PgnGameEntry entry;
	QVERIFY(entry.read(stream));

	// Assert correct result is loaded
	QCOMPARE(entry.tagValue(PgnGameEntry::ResultTag), gameResult);

	// Set up result filter
	PgnGameFilter filter;
	// Let existing filtering logic determine which color is each player based on name in PGN
	filter.setPlayer(firstPlayer, Chess::Side::NoSide);
	filter.setResult(resultFilter);
	filter.setResultInverted(isInverted);

	// Act
	bool actualResult = entry.match(filter);

	// Assert
	QCOMPARE(actualResult, expected);
}
QTEST_MAIN(tst_PgnGameEntry)
#include "tst_pgngameentry.moc"

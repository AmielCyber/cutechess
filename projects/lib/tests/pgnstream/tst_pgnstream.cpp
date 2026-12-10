#include <QtTest/QTest>
#include <QBuffer>
#include <pgnstream.h>

class tst_PgnStream: public QObject
{
	Q_OBJECT

private slots:
	void nextGame_data();
	void nextGame();
	void nextRead_data();
	void nextRead();
};

void tst_PgnStream::nextGame_data()
{
	QTest::addColumn<QByteArray>("pgn");
	QTest::addColumn<bool>("expected");

	QTest::newRow("simple-comment")
		<< QByteArray("{[Ignored]} [Event \"Actual\"]")
		<< true;
	QTest::newRow("nested-comment")
		<< QByteArray("{Outer {Inner} [Ignored]} [Event \"Actual\"]")
		<< true;
	QTest::newRow("unclosed-comment")
		<< QByteArray("{Outer [Ignored]")
		<< false;
	QTest::newRow("single-line-comment")
		<< QByteArray("; [Event \"Ignored\"]\n[Event \"Actual\"]")
		<< true;
	QTest::newRow("escape-line")
		<< QByteArray("% [Event \"Ignored\"]\n[Event \"Actual\"]")
		<< true;
	QTest::newRow("nested-variation")
		<< QByteArray("(e4 (d4) [Event \"Ignored\"])[Event \"Actual\"]")
		<< true;
}

void tst_PgnStream::nextGame()
{
	// Arrange
	QFETCH(QByteArray, pgn);
	QFETCH(bool, expected);

	QBuffer buffer(&pgn);
	QVERIFY(buffer.open(QIODevice::ReadOnly));
	PgnStream stream(&buffer);

	// Act
	bool result = stream.nextGame();

	// Assert
	QCOMPARE(result, expected);
	if(expected)
	{
		// Assert tags where registered
		QCOMPARE(stream.readNext(), PgnStream::PgnTag);
		QCOMPARE(stream.tagName(), QByteArray("Event"));
		QCOMPARE(stream.tagValue(), QByteArray("Actual"));
	}
}

void tst_PgnStream::nextRead_data()
{
	QTest::addColumn<QByteArray>("comment");
	QTest::addColumn<QByteArray>("expected");

	QTest::newRow("simple-comment")
		<< QByteArray("{Good move}")
		<< QByteArray("Good move");
	QTest::newRow("nested-comment")
		<< QByteArray("{Outer {Inner} End}")
		<< QByteArray("Outer {Inner} End");
	QTest::newRow("nested-variation")
		<< QByteArray("(e4 (d4) e5)")
		<< QByteArray("e4 (d4) e5");

}

void tst_PgnStream::nextRead()
{
	// Arrange
	QFETCH(QByteArray, comment);
	QFETCH(QByteArray, expected);

	QByteArray pgn = "[Event \"Test\"]\n" + comment + " *";

	QBuffer buffer(&pgn);
	QVERIFY(buffer.open(QIODevice::ReadOnly));
	PgnStream stream(&buffer);

	// Position stream to the comment
	QVERIFY(stream.nextGame());
	QCOMPARE(stream.readNext(), PgnStream::PgnTag);

	// Act
	// Read comment from stream
	auto result = stream.readNext();

	// Assert
	QCOMPARE(result, PgnStream::PgnComment);
	// Comment is extracted without sorrounding comment blocks
	QCOMPARE(stream.tokenString(), expected);

	// Assert parsing comment stop at the correct delimeter
	// Should be at the PGN game result string
	QCOMPARE(stream.readNext(), PgnStream::PgnResult);
	QCOMPARE(stream.tokenString(), QByteArray("*"));
}

QTEST_APPLESS_MAIN(tst_PgnStream)
#include "tst_pgnstream.moc"
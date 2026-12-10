#include <QtTest/QTest>
#include <QBuffer>
#include <pgnstream.h>

class tst_PgnStream: public QObject
{
	Q_OBJECT

private slots:
	void nextGame_data();
	void nextGame();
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

QTEST_APPLESS_MAIN(tst_PgnStream)
#include "tst_pgnstream.moc"
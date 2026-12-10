#include <QtTest/QTest>
#include <QDebug>
#include <moveevaluation.h>

class tst_MoveEvaluation: public QObject
{
	Q_OBJECT

private slots:
	void scoreText_data() const;
	void scoreText();
};

void tst_MoveEvaluation::scoreText_data() const
{
	QTest::addColumn<bool>("isBookEvaluation");
	QTest::addColumn<int>("depth");
	QTest::addColumn<int>("score");
	QTest::addColumn<QString>("expected");

	const int mateScore = MoveEvaluation::MATE_SCORE;
	const int nullScore = MoveEvaluation::NULL_SCORE;


	// Early return evaluation
	QTest::newRow("book-evaluation")
		<< true << 0 << nullScore << QString("book");
	QTest::newRow("null-score")
		<< false << 10 << nullScore << QString();
	// Depth > 0
	QTest::newRow("zero-depth")
		<< false << 0 << 150 << QString();
	// Scores
	QTest::newRow("positive-score")
		<< false << 10 << 150 << QString("+1.50");
	QTest::newRow("negative-score")
		<< false << 10 << -150 << QString("-1.50");
	QTest::newRow("zero-score")
		<< false << 10 << 0 << QString("0.00");
	QTest::newRow("positive-mate")
		<< false << 10 << mateScore-3 << QString("+M3");
	QTest::newRow("negative-mate")
		<< false << 10 << -1*(mateScore-3) << QString("-M3");
	// Mate thresholds
	QTest::newRow("at-mate-threshold")
		<< false << 10 << mateScore-200 << QString("+9998.00");
	QTest::newRow("above-mate-threshold")
		<< false << 10 << mateScore-199 << QString("+M199");
	QTest::newRow("below-mate-threshold")
		<< false << 10 << mateScore-201 << QString("+9997.99");
	QTest::newRow("mate-in-one")
		<< false << 10 << mateScore-1 << QString("+M1");
	QTest::newRow("exact-mate-score")
		<< false << 10 << mateScore << QString("+10000.00");


}

void tst_MoveEvaluation::scoreText()
{
	// Arrange
	QFETCH(bool, isBookEvaluation);
	QFETCH(int, depth);
	QFETCH(int, score);
	QFETCH(QString, expected);

	MoveEvaluation moveEvaluation;
	moveEvaluation.setBookEval(isBookEvaluation);
	moveEvaluation.setDepth(depth);
	moveEvaluation.setScore(score);

	// Act
	auto result = moveEvaluation.scoreText();

	qDebug() << "RESULT: " << result;

	// Assert
	QCOMPARE(result, expected);
}

QTEST_APPLESS_MAIN(tst_MoveEvaluation)
#include "tst_moveevaluation.moc"
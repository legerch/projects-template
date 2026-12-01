#include "gtest/gtest.h"

#include <QCoreApplication>

/*!
 * Custom main: only needed when tests use Qt classes requiring an application instance (QTimer, QNetworkAccessManager, etc...).
 * Tests waiting for a signal must use "QSignalSpy::wait()" or "QTest::qWait()" (events are processed while waiting),
 * same behaviour than Qt "QTEST_MAIN()" macro.
 */
int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);

    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
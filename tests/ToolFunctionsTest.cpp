#include <QtTest>

#include "tools/ToolFunctions.h"
#include "tools/draw/EraserTool.h"

class ToolFunctionsTest : public QObject
{
    Q_OBJECT

private slots:
    void layerInitializesCurvedLinePointStorage()
    {
        layer target(1, 1);

        QVERIFY(target.toolPoints);
        QVERIFY((*target.toolPoints)[TOOLPOINTS::CurvedLine].empty());
    }

    void applyingPaintToTransparentLayerPreservesItsAlpha()
    {
        layer target(1, 1);
        layer paint(1, 1);
        const QColor expected(220, 45, 90, 128);
        paint.img.setPixelColor(0, 0, expected);

        applyLayer(target, paint);

        QCOMPARE(target.img.pixelColor(0, 0), expected);
    }

    void erasingTransparentlyReducesExistingAlpha()
    {
        layer target(1, 1);
        layer eraserMask(1, 1);
        target.img.setPixelColor(0, 0, QColor(220, 45, 90, 255));
        eraserMask.img.setPixelColor(0, 0, QColor(0, 0, 0, 128));

        eraseLayer(target, eraserMask);

        QCOMPARE(target.img.pixelColor(0, 0).alpha(), 127);
    }

    void eraserToolUsesConfiguredIntensity()
    {
        layer target(1, 1);
        layer eraserMask(1, 1);
        target.img.fill(Qt::red);
        EraserTool eraser(target, eraserMask, 0, 128);

        eraser.press(0, 0, InputContext());
        eraser.release(0, 0, InputContext());

        QCOMPARE(target.img.pixelColor(0, 0).alpha(), 127);
        QCOMPARE(eraserMask.img.pixelColor(0, 0).alpha(), 0);
    }
    void ellipseConnectsUpperAndLowerHalvesForFractionalRadius()
    {
        layer target(100, 100);
        const QColor color(Qt::black);

        drawElipse(target, color, 40, 40, 44, 47, 1);

        QCOMPARE(target.img.pixelColor(44, 41), color);
    }
};

QTEST_APPLESS_MAIN(ToolFunctionsTest)
#include "ToolFunctionsTest.moc"

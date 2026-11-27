#ifndef LAYERTAB_H
#define LAYERTAB_H

#include <QGroupBox>
#include <QListWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSlider>

class QMenu;

class LayerTab : public QGroupBox
{
    Q_OBJECT
private:
    QListWidget* layerSelection;

    QSlider* opacitySlider;
    QWidget* controlButtons;
    QPushButton* addLayerButton;
    QPushButton* removeLayerButton;
    QPushButton* moveLayerUpButton;
    QPushButton* moveLayerDownButton;
    QPushButton* changeLayerModeButton;
    QVBoxLayout* tabLayout;

    QMenu* layerTypeMenu;

public:
    explicit LayerTab(QWidget* parent = nullptr);

    void setLayerCount(int count, int activeIndex, int opacity);
    void setOpacityValue(int opacity);

signals:
    void layerSelected(int index);
    void requestToAddLayer(int index);
    void requestToRemoveLayer(int index);
    void requestToMoveLayerUp(int index);
    void requestToMoveLayerDown(int index);
    void requestToChangeLayerMode(int index);
    void requestToChangeLayerOpacity(int newOpacity);
};

#endif // LAYERTAB_H

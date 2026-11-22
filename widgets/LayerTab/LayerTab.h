#ifndef LAYERTAB_H
#define LAYERTAB_H
#include <QGroupBox>
#include <QScrollArea>
#include <QSlider>
#include <QPushButton>

class LayerTab : public QGroupBox
{
public:
    QScrollArea* layerSelection;
    QSlider* opacitySlider;
    QPushButton* addLayer;
    QPushButton* removeLayer;
    QPushButton* moveLayerUp;
    QPushButton* moveLayerDown;
    QPushButton* changeLayerMode;
    LayerTab();
};

#endif // LAYERTAB_H

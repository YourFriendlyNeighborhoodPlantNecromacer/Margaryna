#include "LayerTab.h"
#include <QGridLayout>
#include <QPushButton>
#include <QSignalBlocker>

LayerTab::LayerTab(QWidget* parent) : QGroupBox(tr("Layers"), parent), layerSelection(new QListWidget(this))
{
    tabLayout = new QVBoxLayout(this);
    tabLayout->addWidget(layerSelection);

    controlButtons = new QWidget(this);
    auto* buttonLayout = new QGridLayout(controlButtons);
    buttonLayout->setContentsMargins(0, 0, 0, 0);

    addLayerButton = new QPushButton("+", controlButtons);
    removeLayerButton = new QPushButton("-", controlButtons);
    moveLayerUpButton = new QPushButton("/\\", controlButtons);
    moveLayerDownButton = new QPushButton("\\/", controlButtons);
    changeLayerModeButton = new QPushButton("*", controlButtons);
    buttonLayout->addWidget(addLayerButton, 0, 0, 1, 2);
    buttonLayout->addWidget(removeLayerButton, 0, 2, 1, 2);
    buttonLayout->addWidget(changeLayerModeButton, 0, 4, 1, 2);
    buttonLayout->addWidget(moveLayerUpButton, 1, 0, 1, 3);
    buttonLayout->addWidget(moveLayerDownButton, 1, 3, 1, 3);

    addLayerButton->setToolTip(tr("Add layer"));
    removeLayerButton->setToolTip(tr("Remove layer"));
    moveLayerUpButton->setToolTip(tr("Move layer up"));
    moveLayerDownButton->setToolTip(tr("Move layer down"));
    changeLayerModeButton->setToolTip(tr("Change layer mode"));
    changeLayerModeButton->setEnabled(false);
    changeLayerModeButton->setToolTip(tr("Layer blend modes are not implemented yet"));

    opacitySlider = new QSlider(Qt::Horizontal);
    buttonLayout->addWidget(opacitySlider, 2, 0, 1, 6);
    opacitySlider->setRange(0, 255);
    opacitySlider->setValue(255);
    opacitySlider->setToolTip(tr("Slider to change opacity"));

    tabLayout->addWidget(controlButtons);

    connect(layerSelection, &QListWidget::currentRowChanged, this, [this](int index) {
        emit layerSelected(index);
        removeLayerButton->setEnabled(layerSelection->count() > 1);
        moveLayerUpButton->setEnabled(index > 0);
        moveLayerDownButton->setEnabled(index >= 0 && index < layerSelection->count() - 1);
    });
    connect(addLayerButton, &QPushButton::clicked, this, [this] {
        const int index = layerSelection->currentRow();
        if(index>=0)emit requestToAddLayer(index);
    });
    connect(removeLayerButton, &QPushButton::clicked, this, [this] {
        const int index = layerSelection->currentRow();
        if(index>=0)emit requestToRemoveLayer(index);
    });
    connect(moveLayerUpButton, &QPushButton::clicked, this, [this] {
        const int index = layerSelection->currentRow();
        if(index>=0)emit requestToMoveLayerUp(index);
    });
    connect(moveLayerDownButton, &QPushButton::clicked, this, [this] {
        const int index = layerSelection->currentRow();
        if(index>=0)emit requestToMoveLayerDown(index);
    });
    connect(changeLayerModeButton, &QPushButton::clicked, this, [this] {
        const int index = layerSelection->currentRow();
        if(index>=0)emit requestToChangeLayerMode(index);
    });
    connect(opacitySlider, &QSlider::valueChanged, this, [this] {
        emit requestToChangeLayerOpacity(opacitySlider->value());
    });
}

void LayerTab::setLayerCount(int count, int activeIndex, int opacity)
{
    const QSignalBlocker blocker(layerSelection);
    layerSelection->clear();

    for (int index = 0; index < count; ++index) {
        layerSelection->addItem(tr("Layer %1").arg(index + 1));
    }

    layerSelection->setCurrentRow(count > 0 ? activeIndex : -1);
    removeLayerButton->setEnabled(count > 1);
    moveLayerUpButton->setEnabled(activeIndex > 0);
    moveLayerDownButton->setEnabled(activeIndex >= 0 && activeIndex < count - 1);
    setOpacityValue(opacity);
}

void LayerTab::setOpacityValue(int opacity)
{
    const QSignalBlocker blocker(opacitySlider);
    opacitySlider->setValue(opacity);
}

/*
    QListWidget* layerSelection;

    QSlider opacitySlider;
    QWidget buttonsWidget;
    QHBoxLayout buttonLayout;
    QPushButton addLayerButton;
    QPushButton removeLayerButton;
    QPushButton moveLayerUpButton;
    QPushButton moveLayerdownButton;
    QPushButton changeModeButton;
    QVBoxLayout tabLayout;

    QMenu* layerTypeMenu;
*/

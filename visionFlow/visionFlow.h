#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_visionFlow.h"
#include <memory>
namespace QtNodes {
    class DataFlowGraphicsScene;
    class DataFlowGraphModel;
    class NodeDelegateModelRegistry;
    class UndoStack;
}


QT_BEGIN_NAMESPACE

namespace Ui {
    class visionFlow;
}

QT_END_NAMESPACE

class visionFlow : public QMainWindow
{
    Q_OBJECT

public:
    visionFlow(QWidget *parent = nullptr);
    ~visionFlow();
protected:
    void mouseMoveEvent(QMouseEvent* event) override;

private slots:
    void onActionSaveTriggered();

    void onActionLoadTriggered();

private:
    std::shared_ptr<QtNodes::NodeDelegateModelRegistry> registerDataModels();

private:
    //Ui::MainWindow* ui;
    QtNodes::DataFlowGraphModel* m_model = nullptr;
    QtNodes::DataFlowGraphicsScene* m_scene = nullptr;

    QMap<QString, QStringList> m_mapGroupNames;

    Ui::visionFlowClass ui;
};


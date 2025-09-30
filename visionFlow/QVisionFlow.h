#pragma once

#include <QMainWindow>
#include "ui_QVisionFlow.h"
#include <memory>
namespace QtNodes {
    class DataFlowGraphicsScene;
    class DataFlowGraphModel;
    class NodeDelegateModelRegistry;
    class UndoStack;
}

QT_BEGIN_NAMESPACE
namespace Ui { class QVisionFlowClass; };
QT_END_NAMESPACE

class QVisionFlow : public QMainWindow
{
    Q_OBJECT

public:
    QVisionFlow(QWidget *parent = nullptr);
    ~QVisionFlow();
protected:
    void mouseMoveEvent(QMouseEvent* event) override;

private slots:
    void onActionSaveTriggered();

    void onActionLoadTriggered();

private:
    std::shared_ptr<QtNodes::NodeDelegateModelRegistry> registerDataModels();

private:
    QtNodes::DataFlowGraphModel* m_model = nullptr;
    QtNodes::DataFlowGraphicsScene* m_scene = nullptr;

    QMap<QString, QStringList> m_mapGroupNames;

    Ui::QVisionFlowClass *ui;
};


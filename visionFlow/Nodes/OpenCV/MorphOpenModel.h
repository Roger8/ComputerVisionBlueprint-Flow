//
// Created by pablo on 2/25/24.
//

#ifndef MORPH_OPEN_MODEL_H
#define MORPH_OPEN_MODEL_H

#include <QtNodes/NodeDelegateModel>
#include <QFutureWatcher>
#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/VariantData.h"


namespace Ui {
    class MorphOpenForm;
}

class MorphOpenModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    MorphOpenModel();

    ~MorphOpenModel() override;

    QString caption() const override;

    QString name() const override;

    unsigned nPorts(QtNodes::PortType portType) const override;

    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, const QtNodes::PortIndex portIndex) override;

    std::shared_ptr<QtNodes::NodeData> outData(const QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;

    QImage getImageToProcess() const;

private:
    static QImage processImage(const QImage& image, int kx , int ky,
                                int apertureSize, bool useL2Gradient);

private slots:
    void processFinished();

    void requestProcess();

private:
    QWidget* m_widget = nullptr;
    Ui::MorphOpenForm* m_ui = nullptr;
    // in
    // 0
    std::weak_ptr<ImageData> m_inImageData;
    // 1
    int m_kernel_x = 3;
    // 2
    int m_kernel_y = 3;
    // 3
    int m_apertureSize = 3;
    // 4
    bool m_bEnableOpen = true;

    // out
    std::shared_ptr<ImageData> m_outImageData;
    QImage m_lastImageToProcess;

    QFutureWatcher<QImage> m_watcher;
};


#endif //CANNYMODEL_H

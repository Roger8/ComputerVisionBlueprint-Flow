//
// Created by roger on 9/10/2025.
//

#include "MorphCloseModel.h"
#include "Nodes/Data/DataInclude.h"
#include <opencv2/opencv.hpp>
#include "Nodes/Conversor/MatQt.h"
#include <QtConcurrent/QtConcurrent>
#include "ui_MorphCloseForm.h"

MorphCloseModel::MorphCloseModel() {
    connect(&m_watcher, &QFutureWatcher<QPixmap>::finished, this, &MorphCloseModel::processFinished);
}

MorphCloseModel::~MorphCloseModel() {
}

QString MorphCloseModel::caption() const {
    return QString("MorClose");
}

QString MorphCloseModel::name() const {
    return QString("MorClose");
}

unsigned MorphCloseModel::nPorts(QtNodes::PortType const portType) const {
    switch (portType) {
        case QtNodes::PortType::In:
            return 5;
        case QtNodes::PortType::Out:
            return 1;
        default:
            return 0;
    }
}

QtNodes::NodeDataType MorphCloseModel::dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const {
    if (portType == QtNodes::PortType::In) {
        switch (portIndex) {
            case 0:
                return ImageData().type();
            case 1:
                return VariantData(0.0).typeIn();
            case 2:
                return VariantData(0.0).typeIn();
            case 3:
                return VariantData(0).typeIn();
            case 4:
                return VariantData(false).typeIn();
            default:
                qCritical() << "Invalid port index";
                return ImageData().type();
                break;
        }
    }
    return ImageData().type();
}

void MorphCloseModel::setInData(std::shared_ptr<QtNodes::NodeData> const nodeData, const QtNodes::PortIndex portIndex) {
    switch (portIndex) {
        case 0: {
            m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
            const auto lock = m_inImageData.lock();
            if (!lock) {
                m_outImageData.reset();
                emit dataUpdated(0);
                return;
            } else {
                m_lastImageToProcess = lock->image();
            }
        }
        break;
        case 1: {
            QSignalBlocker blocker(m_ui->sb_kernelX);
            const auto decimalData = std::dynamic_pointer_cast<VariantData>(nodeData);
            if (decimalData && decimalData->metaType() == QMetaType::Int) {
                m_ui->sb_kernelX->setEnabled(false);
                m_ui->sb_kernelX->setValue(decimalData->variant().toInt());
                m_kernel_x = decimalData->variant().toInt();
            } else {
                m_ui->sb_kernelX->setEnabled(true);
            }
        }
        break;
        case 2: {
            QSignalBlocker blocker(m_ui->sb_kernelY);
            const auto decimalData = std::dynamic_pointer_cast<VariantData>(nodeData);
            if (decimalData && decimalData->metaType() == QMetaType::Int){
                m_ui->sb_kernelY->setEnabled(false);
                m_ui->sb_kernelY->setValue(decimalData->variant().toInt());
                m_kernel_y = decimalData->variant().toInt();
            } else {
                m_ui->sb_kernelY->setEnabled(true);
            }
        }
        break;
        case 3: {
            QSignalBlocker blocker(m_ui->sb_apertureSize);
            const auto numericalData = std::dynamic_pointer_cast<VariantData>(nodeData);
            if (numericalData && numericalData->metaType() == QMetaType::Int){
                m_ui->sb_apertureSize->setEnabled(false);
                m_ui->sb_apertureSize->setValue(numericalData->variant().toInt());
                m_apertureSize = numericalData->variant().toInt();
            } else {
                m_ui->sb_apertureSize->setEnabled(true);
            }
        }
        break;
        case 4: {
            const auto booleanData = std::dynamic_pointer_cast<VariantData>(nodeData);
            if (booleanData && booleanData->metaType() == QMetaType::Bool){
                m_ui->cb_gradient->setEnabled(false);
                m_bEnableOpen = booleanData->variant().toBool();
                m_ui->cb_gradient->setChecked(m_bEnableOpen);
            }
            else {
                m_ui->cb_gradient->setEnabled(true);
            }
        }
        break;

        default:
            qCritical() << "Invalid port index";
            break;
    }

    requestProcess();
}

std::shared_ptr<QtNodes::NodeData> MorphCloseModel::outData(const QtNodes::PortIndex port) {
    return m_outImageData;
}

QWidget* MorphCloseModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        m_ui = new Ui::MorphCloseForm();
        m_ui->setupUi(m_widget);
        // connect the QDoubleSpinBox sb_kernelX, sb_kernelY
        connect(m_ui->sb_kernelX, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](double value) {
            m_kernel_x = value;
            m_lastImageToProcess = getImageToProcess();
            requestProcess();
        });
        connect(m_ui->sb_kernelY, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](double value) {
            m_kernel_y = value;
            m_lastImageToProcess = getImageToProcess();
            requestProcess();
        });
        connect(m_ui->sb_apertureSize, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
            m_apertureSize = value;
            m_lastImageToProcess = getImageToProcess();
            requestProcess();
        });
        connect(m_ui->cb_gradient, &QCheckBox::stateChanged, this, [this](int state) {
            m_bEnableOpen = state == Qt::Checked;
            m_lastImageToProcess = getImageToProcess();
            requestProcess();
        });
    }
    return m_widget;
}

QImage MorphCloseModel::getImageToProcess() const {
    const auto imagePtr = m_inImageData.lock();
    if (!imagePtr) {
        return QImage();
    }
    return imagePtr->image();
}

void MorphCloseModel::processFinished() {
    m_outImageData = std::make_shared<ImageData>(m_watcher.result());
    emit dataUpdated(0);
    requestProcess();
}

void MorphCloseModel::requestProcess() {
    if (m_watcher.isRunning()) {
        m_watcher.cancel();
    }
    if (m_lastImageToProcess.isNull()) {
        return;
    }

    const auto future = QtConcurrent::run(processImage, m_lastImageToProcess, m_kernel_x, m_kernel_y,
                                          m_apertureSize, m_bEnableOpen);
    m_lastImageToProcess = QImage();
    m_watcher.setFuture(future);
}

QImage MorphCloseModel::processImage(const QImage& image, const  int kx, const int ky,
                                const int apertureSize,
                                const bool useL2Gradient) {
    const cv::Mat src = QImageToMat(image);
    cv::Mat dst;
    try {
        int iterations = 1; //迭代次数为1
        cv::Mat element = cv::getStructuringElement(cv::MORPH_RECT,
            cv::Size(kx, ky), cv::Point(-1, -1));
        cv::morphologyEx(src, dst, cv::MORPH_OPEN, element, cv::Point(-1, -1), iterations);

    } catch (cv::Exception& e) {
        qDebug() << e.what();
        return QImage();
    }
    return MatToQImage(dst);
}

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>
#include <QCheckBox>
#include "GearVisualizerWidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onCalculateClicked();
    void onClearClicked();
    void onInputChangedAutoCalc();

private:
    void applyEngineeringTheme();
    void setErrorBanner(const QString& message);
    void clearErrorBanner();

    QLineEdit* m_driverTeethEdit = nullptr;
    QLineEdit* m_drivenTeethEdit = nullptr;
    QLineEdit* m_inputSpeedEdit = nullptr;
    QLineEdit* m_inputTorqueEdit = nullptr;
    QLineEdit* m_efficiencyEdit = nullptr;
    QCheckBox* m_autoCalcCheck = nullptr;

    QPushButton* m_calculateBtn = nullptr;
    QPushButton* m_clearBtn = nullptr;

    QLabel* m_errorLabel = nullptr;
    QLabel* m_gearRatioValue = nullptr;
    QLabel* m_outputSpeedValue = nullptr;
    QLabel* m_outputTorqueValue = nullptr;
    QLabel* m_interpretationValue = nullptr;

    QListWidget* m_historyList = nullptr;
    GearVisualizerWidget* m_visualizer = nullptr;
};

#endif // MAINWINDOW_H

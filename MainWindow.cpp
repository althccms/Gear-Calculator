#include "MainWindow.h"
#include "GearCalculator.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QFont>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Gear Ratio Calculator — Speed & Torque Analysis");
    resize(1120, 720);

    applyEngineeringTheme();

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(20, 16, 20, 16);
    rootLayout->setSpacing(14);

    // Header banner
    QLabel* titleLabel = new QLabel("GEAR RATIO CALCULATOR & MESHING VISUALIZER");
    titleLabel->setObjectName("TitleLabel");
    QLabel* subtitleLabel = new QLabel("Mechanical Engineering Speed & Torque Transmission Dashboard");
    subtitleLabel->setObjectName("SubtitleLabel");

    QVBoxLayout* headerLayout = new QVBoxLayout();
    headerLayout->setSpacing(2);
    headerLayout->addWidget(titleLabel);
    headerLayout->addWidget(subtitleLabel);
    rootLayout->addLayout(headerLayout);

    // Error banner
    m_errorLabel = new QLabel();
    m_errorLabel->setObjectName("ErrorBanner");
    m_errorLabel->setWordWrap(true);
    m_errorLabel->hide();
    rootLayout->addWidget(m_errorLabel);

    // Main two-column dashboard
    QHBoxLayout* bodyLayout = new QHBoxLayout();
    bodyLayout->setSpacing(16);

    // Left column: Inputs & Results
    QVBoxLayout* leftCol = new QVBoxLayout();
    leftCol->setSpacing(14);

    QGroupBox* inputGroup = new QGroupBox("GEAR & INPUT PARAMETERS");
    QGridLayout* inputGrid = new QGridLayout(inputGroup);
    inputGrid->setHorizontalSpacing(10);
    inputGrid->setVerticalSpacing(10);

    m_driverTeethEdit = new QLineEdit("12");
    m_drivenTeethEdit = new QLineEdit("24");
    m_inputSpeedEdit = new QLineEdit("120");
    m_inputTorqueEdit = new QLineEdit("50");
    m_efficiencyEdit = new QLineEdit("100.0");

    m_driverTeethEdit->setPlaceholderText("e.g., 12");
    m_drivenTeethEdit->setPlaceholderText("e.g., 24");
    m_inputSpeedEdit->setPlaceholderText("e.g., 120 (RPM)");
    m_inputTorqueEdit->setPlaceholderText("e.g., 50 (N*m)");
    m_efficiencyEdit->setPlaceholderText("100.0 for ideal gear");

    inputGrid->addWidget(new QLabel("Driver Gear Teeth (T1):"), 0, 0);
    inputGrid->addWidget(m_driverTeethEdit, 0, 1);

    inputGrid->addWidget(new QLabel("Driven Gear Teeth (T2):"), 1, 0);
    inputGrid->addWidget(m_drivenTeethEdit, 1, 1);

    inputGrid->addWidget(new QLabel("Input Speed N1 (RPM):"), 2, 0);
    inputGrid->addWidget(m_inputSpeedEdit, 2, 1);

    inputGrid->addWidget(new QLabel("Input Torque tau1 (N*m):"), 3, 0);
    inputGrid->addWidget(m_inputTorqueEdit, 3, 1);

    inputGrid->addWidget(new QLabel("Efficiency eta (%):"), 4, 0);
    inputGrid->addWidget(m_efficiencyEdit, 4, 1);

    m_autoCalcCheck = new QCheckBox("Automatic calculation on input change");
    m_autoCalcCheck->setChecked(true);
    inputGrid->addWidget(m_autoCalcCheck, 5, 0, 1, 2);

    m_calculateBtn = new QPushButton("CALCULATE");
    m_calculateBtn->setObjectName("CalculateButton");
    m_calculateBtn->setMinimumHeight(38);

    m_clearBtn = new QPushButton("CLEAR / RESET");
    m_clearBtn->setObjectName("ClearButton");
    m_clearBtn->setMinimumHeight(38);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->addWidget(m_calculateBtn);
    btnLayout->addWidget(m_clearBtn);
    inputGrid->addLayout(btnLayout, 6, 0, 1, 2);

    leftCol->addWidget(inputGroup);

    // Results section
    QGroupBox* resultsGroup = new QGroupBox("CALCULATED OUTPUTS & INTERPRETATION");
    QGridLayout* resGrid = new QGridLayout(resultsGroup);
    resGrid->setHorizontalSpacing(10);
    resGrid->setVerticalSpacing(8);

    m_gearRatioValue = new QLabel("--");
    m_outputSpeedValue = new QLabel("-- RPM");
    m_outputTorqueValue = new QLabel("-- N*m");
    m_interpretationValue = new QLabel("Enter parameters and click CALCULATE.");
    m_interpretationValue->setWordWrap(true);
    m_interpretationValue->setObjectName("InterpretationText");

    for (QLabel* valLbl : {m_gearRatioValue, m_outputSpeedValue, m_outputTorqueValue}) {
        valLbl->setObjectName("MetricValue");
    }

    resGrid->addWidget(new QLabel("Gear Ratio (GR):"), 0, 0);
    resGrid->addWidget(m_gearRatioValue, 0, 1);

    resGrid->addWidget(new QLabel("Output Speed (N2):"), 1, 0);
    resGrid->addWidget(m_outputSpeedValue, 1, 1);

    resGrid->addWidget(new QLabel("Output Torque (tau2):"), 2, 0);
    resGrid->addWidget(m_outputTorqueValue, 2, 1);

    resGrid->addWidget(new QLabel("Interpretation:"), 3, 0, Qt::AlignTop);
    resGrid->addWidget(m_interpretationValue, 3, 1);

    leftCol->addWidget(resultsGroup);
    bodyLayout->addLayout(leftCol, 42);

    // Right column: Gear Visualizer + Calculation History
    QVBoxLayout* rightCol = new QVBoxLayout();
    rightCol->setSpacing(14);

    QGroupBox* vizGroup = new QGroupBox("LIVE MESHING GEAR VISUALIZATION");
    QVBoxLayout* vizLayout = new QVBoxLayout(vizGroup);
    m_visualizer = new GearVisualizerWidget(this);
    vizLayout->addWidget(m_visualizer);
    rightCol->addWidget(vizGroup, 62);

    QGroupBox* histGroup = new QGroupBox("CALCULATION HISTORY");
    QVBoxLayout* histLayout = new QVBoxLayout(histGroup);
    m_historyList = new QListWidget(this);
    m_historyList->setMaximumHeight(150);
    histLayout->addWidget(m_historyList);
    rightCol->addWidget(histGroup, 38);

    bodyLayout->addLayout(rightCol, 58);
    rootLayout->addLayout(bodyLayout);

    connect(m_calculateBtn, &QPushButton::clicked, this, &MainWindow::onCalculateClicked);
    connect(m_clearBtn, &QPushButton::clicked, this, &MainWindow::onClearClicked);

    for (QLineEdit* edit : {m_driverTeethEdit, m_drivenTeethEdit, m_inputSpeedEdit, m_inputTorqueEdit, m_efficiencyEdit}) {
        connect(edit, &QLineEdit::textChanged, this, &MainWindow::onInputChangedAutoCalc);
    }

    onCalculateClicked();
}

void MainWindow::applyEngineeringTheme() {
    setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #0A192F;
            color: #E6F1FF;
            font-family: "Segoe UI", "Inter", "Helvetica Neue", Arial, sans-serif;
            font-size: 13px;
        }
        QLabel#TitleLabel {
            font-size: 20px;
            font-weight: 700;
            color: #FFFFFF;
            letter-spacing: 0.5px;
        }
        QLabel#SubtitleLabel {
            font-size: 12px;
            color: #7DD3FC;
        }
        QGroupBox {
            background-color: #112240;
            border: 1px solid #1E3A5F;
            border-radius: 8px;
            margin-top: 10px;
            padding-top: 14px;
            font-weight: 700;
            color: #7DD3FC;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 6px;
        }
        QLineEdit {
            background-color: #0A192F;
            color: #FFFFFF;
            border: 1px solid #234876;
            border-radius: 5px;
            padding: 6px 8px;
        }
        QLineEdit:focus {
            border: 1px solid #38BDF8;
        }
        QCheckBox {
            color: #CBD5E1;
        }
        QPushButton#CalculateButton {
            background-color: #0284C7;
            color: #FFFFFF;
            font-weight: 700;
            border: none;
            border-radius: 6px;
            padding: 8px 14px;
        }
        QPushButton#CalculateButton:hover {
            background-color: #0EA5E9;
        }
        QPushButton#ClearButton {
            background-color: #1E293B;
            color: #E2E8F0;
            border: 1px solid #334155;
            font-weight: 600;
            border-radius: 6px;
            padding: 8px 14px;
        }
        QPushButton#ClearButton:hover {
            background-color: #334155;
        }
        QLabel#MetricValue {
            color: #7DD3FC;
            font-weight: 700;
            font-size: 14px;
        }
        QLabel#InterpretationText {
            color: #F8FAFC;
        }
        QLabel#ErrorBanner {
            background-color: #450A0A;
            color: #FECACA;
            border: 1px solid #EF4444;
            border-radius: 6px;
            padding: 8px 12px;
            font-weight: 600;
        }
        QListWidget {
            background-color: #0A192F;
            color: #E2E8F0;
            border: 1px solid #234876;
            border-radius: 5px;
            padding: 4px;
        }
    )");
}

void MainWindow::setErrorBanner(const QString& message) {
    m_errorLabel->setText("Input Error: " + message);
    m_errorLabel->show();
}

void MainWindow::clearErrorBanner() {
    m_errorLabel->hide();
    m_errorLabel->clear();
}

void MainWindow::onInputChangedAutoCalc() {
    if (m_autoCalcCheck && m_autoCalcCheck->isChecked()) {
        onCalculateClicked();
    }
}

void MainWindow::onCalculateClicked() {
    bool okT1 = false, okT2 = false, okN1 = false, okTau1 = false, okEff = false;

    const int t1 = m_driverTeethEdit->text().trimmed().toInt(&okT1);
    const int t2 = m_drivenTeethEdit->text().trimmed().toInt(&okT2);
    const double n1 = m_inputSpeedEdit->text().trimmed().toDouble(&okN1);
    const double tau1 = m_inputTorqueEdit->text().trimmed().toDouble(&okTau1);
    const double eff = m_efficiencyEdit->text().trimmed().isEmpty()
                           ? 100.0
                           : m_efficiencyEdit->text().trimmed().toDouble(&okEff);

    if (!okT1 || !okT2 || !okN1 || !okTau1 || (!m_efficiencyEdit->text().trimmed().isEmpty() && !okEff)) {
        setErrorBanner("Please enter valid numeric values in all required input fields.");
        return;
    }

    GearInput input{t1, t2, n1, tau1, eff};
    const GearResult res = GearCalculator::calculate(input);

    if (!res.valid) {
        setErrorBanner(res.errorMessage);
        return;
    }

    clearErrorBanner();
    m_gearRatioValue->setText(QString("%1 : 1 (%2)").arg(res.gearRatio, 0, 'f', 3).arg(res.gearRatio, 0, 'f', 4));
    m_outputSpeedValue->setText(QString("%1 RPM").arg(res.outputSpeedRpm, 0, 'f', 2));
    m_outputTorqueValue->setText(QString("%1 N*m").arg(res.outputTorqueNm, 0, 'f', 2));
    m_interpretationValue->setText(res.fullInterpretation);

    m_visualizer->setGearParameters(t1, t2, n1, res.outputSpeedRpm, true);

    // Avoid flooding history while typing during auto-calculation unless triggered manually
    if (sender() == m_calculateBtn || m_historyList->count() == 0) {
        m_historyList->insertItem(0, res.historyEntry);
    }
}

void MainWindow::onClearClicked() {
    const bool prevAuto = m_autoCalcCheck->isChecked();
    m_autoCalcCheck->setChecked(false);

    m_driverTeethEdit->clear();
    m_drivenTeethEdit->clear();
    m_inputSpeedEdit->clear();
    m_inputTorqueEdit->clear();
    m_efficiencyEdit->setText("100.0");

    m_autoCalcCheck->setChecked(prevAuto);

    clearErrorBanner();
    m_gearRatioValue->setText("--");
    m_outputSpeedValue->setText("-- RPM");
    m_outputTorqueValue->setText("-- N*m");
    m_interpretationValue->setText("Inputs cleared. Enter gear parameters to calculate.");
    m_historyList->clear();
    m_visualizer->resetVisualization();
}

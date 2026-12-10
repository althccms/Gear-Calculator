#ifndef GEARCALCULATOR_H
#define GEARCALCULATOR_H

#include <QString>

struct GearInput {
    int driverTeeth = 0;          // T1
    int drivenTeeth = 0;          // T2
    double inputSpeedRpm = 0.0;   // N1 (RPM)
    double inputTorqueNm = 0.0;   // tau1 (N*m)
    double efficiencyPct = 100.0; // eta (%), 100.0 = ideal gear system
};

struct GearResult {
    bool valid = false;
    QString errorMessage;

    double gearRatio = 0.0;       // GR = T2 / T1
    double outputSpeedRpm = 0.0;  // N2 = N1 / GR
    double outputTorqueNm = 0.0;  // tau2 = tau1 * GR * (eta / 100)
    double efficiencyPct = 100.0;

    QString speedSummary;
    QString torqueSummary;
    QString directionSummary;
    QString fullInterpretation;
    QString historyEntry;
};

class GearCalculator {
public:
    static GearResult calculate(const GearInput& input);
};

#endif // GEARCALCULATOR_H 
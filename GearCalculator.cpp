#include "GearCalculator.h"
#include <cmath>

GearResult GearCalculator::calculate(const GearInput& input) {
    GearResult res;
    res.efficiencyPct = input.efficiencyPct;

    if (input.driverTeeth <= 0) {
        res.errorMessage = "Driver Gear Teeth (T1) must be a positive integer greater than 0.";
        return res;
    }
    if (input.drivenTeeth <= 0) {
        res.errorMessage = "Driven Gear Teeth (T2) must be a positive integer greater than 0.";
        return res;
    }
    if (input.driverTeeth > 500 || input.drivenTeeth > 500) {
        res.errorMessage = "Gear tooth counts must be 500 or fewer for accurate visualization.";
        return res;
    }
    if (!std::isfinite(input.inputSpeedRpm) || input.inputSpeedRpm < 0.0) {
        res.errorMessage = "Input Speed (N1) must be 0 or a positive number (RPM).";
        return res;
    }
    if (!std::isfinite(input.inputTorqueNm) || input.inputTorqueNm < 0.0) {
        res.errorMessage = "Input Torque (tau1) must be 0 or a positive number (N*m).";
        return res;
    }
    if (!std::isfinite(input.efficiencyPct) || input.efficiencyPct <= 0.0 || input.efficiencyPct > 100.0) {
        res.errorMessage = "Mechanical Efficiency must be greater than 0% and up to 100%.";
        return res;
    }

    const double t1 = static_cast<double>(input.driverTeeth);
    const double t2 = static_cast<double>(input.drivenTeeth);

    // Core Mechanical Engineering formulas
    res.gearRatio = t2 / t1;
    res.outputSpeedRpm = input.inputSpeedRpm / res.gearRatio;
    res.outputTorqueNm = input.inputTorqueNm * res.gearRatio * (input.efficiencyPct / 100.0);

    // Speed interpretation
    if (input.drivenTeeth > input.driverTeeth) {
        res.speedSummary = "Speed DECREASES (Speed Reduction)";
    } else if (input.drivenTeeth < input.driverTeeth) {
        res.speedSummary = "Speed INCREASES (Speed Overdrive)";
    } else {
        res.speedSummary = "Speed UNCHANGED (1:1 Direct Transfer)";
    }

    // Torque interpretation (accounting for gear ratio and efficiency)
    const double idealTorque = input.inputTorqueNm * res.gearRatio;
    if (res.outputTorqueNm > input.inputTorqueNm + 1e-9) {
        res.torqueSummary = "Torque INCREASES (Torque Amplification)";
    } else if (res.outputTorqueNm < input.inputTorqueNm - 1e-9) {
        res.torqueSummary = "Torque DECREASES (Torque Reduction)";
    } else {
        res.torqueSummary = "Torque UNCHANGED";
    }

    res.directionSummary = "External meshing gears rotate in OPPOSITE directions; "
                           "the larger gear rotates more slowly than the smaller gear.";

    const QString effNote = (std::abs(input.efficiencyPct - 100.0) < 1e-6)
        ? QString("Ideal system (100% efficiency): output torque matches %1 N*m.")
              .arg(idealTorque, 0, 'f', 2)
        : QString("With %1% efficiency: ideal torque is %2 N*m, adjusted output is %3 N*m.")
              .arg(input.efficiencyPct, 0, 'f', 1)
              .arg(idealTorque, 0, 'f', 2)
              .arg(res.outputTorqueNm, 0, 'f', 2);

    res.fullInterpretation = QString("%1 | %2.\n%3 %4")
                                 .arg(res.speedSummary, res.torqueSummary, res.directionSummary, effNote);

    res.historyEntry = QString("T1=%1, T2=%2 | GR=%3:1 | N2=%4 RPM | tau2=%5 N*m (eff=%6%)")
                           .arg(input.driverTeeth)
                           .arg(input.drivenTeeth)
                           .arg(res.gearRatio, 0, 'f', 3)
                           .arg(res.outputSpeedRpm, 0, 'f', 2)
                           .arg(res.outputTorqueNm, 0, 'f', 2)
                           .arg(input.efficiencyPct, 0, 'f', 1);

    res.valid = true;
    return res;
}

#include "GearVisualizerWidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>
#include <algorithm>

GearVisualizerWidget::GearVisualizerWidget(QWidget* parent)
    : QWidget(parent) {
    setMinimumHeight(300);
    connect(&m_timer, &QTimer::timeout, this, &GearVisualizerWidget::onTick);
    m_timer.start(16); // ~60 FPS
}

void GearVisualizerWidget::setGearParameters(int driverTeeth, int drivenTeeth,
                                              double driverRpm, double drivenRpm, bool animate) {
    m_driverTeeth = std::max(5, driverTeeth);
    m_drivenTeeth = std::max(5, drivenTeeth);
    m_driverRpm = driverRpm;
    m_drivenRpm = drivenRpm;
    m_animating = animate && (driverRpm > 0.0);
    update();
}

void GearVisualizerWidget::resetVisualization() {
    m_driverTeeth = 12;
    m_drivenTeeth = 24;
    m_driverRpm = 0.0;
    m_drivenRpm = 0.0;
    m_driverAngle = 0.0;
    m_drivenAngle = 0.0;
    m_animating = false;
    update();
}

void GearVisualizerWidget::onTick() {
    if (!m_animating) {
        return;
    }

    const double dtSec = 0.016;
    // Visual angular speed scaled smoothly so high RPMs remain readable on screen
    const double visualRpm1 = std::min(m_driverRpm, 600.0);
    const double omega1 = (visualRpm1 / 60.0) * 2.0 * M_PI; // rad/s clockwise
    const double ratio = static_cast<double>(m_drivenTeeth) / static_cast<double>(m_driverTeeth);
    const double omega2 = -(omega1 / ratio); // opposite direction (counter-clockwise)

    m_driverAngle += omega1 * dtSec;
    m_drivenAngle += omega2 * dtSec;
    update();
}

void GearVisualizerWidget::drawGear(QPainter& painter, const QPointF& center, double pitchRadius,
                                      int teeth, double angleRad, const QColor& bodyColor,
                                      const QColor& rimColor, const QString& tag) {
    painter.save();
    painter.translate(center);
    painter.rotate(qRadiansToDegrees(angleRad));

    const double addendum = std::max(4.5, pitchRadius * 0.14);
    const double dedendum = std::max(4.0, pitchRadius * 0.12);
    const double outerR = pitchRadius + addendum;
    const double rootR = std::max(10.0, pitchRadius - dedendum);
    const double step = (2.0 * M_PI) / teeth;

    QPainterPath gearPath;
    for (int i = 0; i < teeth; ++i) {
        const double a0 = i * step;
        const double a1 = a0 + step * 0.18;
        const double a2 = a0 + step * 0.32;
        const double a3 = a0 + step * 0.62;
        const double a4 = a0 + step * 0.76;

        QPointF p0(rootR * std::cos(a0), rootR * std::sin(a0));
        QPointF p1(rootR * std::cos(a1), rootR * std::sin(a1));
        QPointF p2(outerR * std::cos(a2), outerR * std::sin(a2));
        QPointF p3(outerR * std::cos(a3), outerR * std::sin(a3));
        QPointF p4(rootR * std::cos(a4), rootR * std::sin(a4));

        if (i == 0) {
            gearPath.moveTo(p0);
        } else {
            gearPath.lineTo(p0);
        }
        gearPath.lineTo(p1);
        gearPath.lineTo(p2);
        gearPath.lineTo(p3);
        gearPath.lineTo(p4);
    }
    gearPath.closeSubpath();

    painter.setPen(QPen(rimColor, 2.0));
    painter.setBrush(bodyColor);
    painter.drawPath(gearPath);

    // Inner hub & bore
    const double hubR = std::max(8.0, rootR * 0.35);
    painter.setBrush(QColor("#0A192F"));
    painter.setPen(QPen(rimColor, 1.8));
    painter.drawEllipse(QPointF(0, 0), hubR, hubR);

    // Spoke indicator line so rotation is easy to track
    painter.setPen(QPen(QColor("#E6F1FF"), 2.5));
    painter.drawLine(QPointF(0, 0), QPointF(rootR * 0.78, 0));

    painter.restore();

    // Unrotated labels below each gear
    painter.setPen(QColor("#E6F1FF"));
    QFont labelFont = painter.font();
    labelFont.setBold(true);
    labelFont.setPointSize(10);
    painter.setFont(labelFont);

    QRectF textRect(center.x() - outerR - 25, center.y() + outerR + 10, (outerR + 25) * 2.0, 44);
    painter.drawText(textRect, Qt::AlignHCenter | Qt::AlignTop,
                     QString("%1\n%2 Teeth").arg(tag).arg(teeth));
}

void GearVisualizerWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.fillRect(rect(), QColor("#0F2342"));

    // Compute proportional pitch radii that fit cleanly within widget bounds
    const double availW = std::max(240.0, width() - 120.0);
    const double availH = std::max(140.0, height() - 110.0);
    const int totalTeeth = m_driverTeeth + m_drivenTeeth;

    // Base module size scaled to fit horizontally and vertically
    double modulePx = (availW * 0.85) / totalTeeth;
    double r1 = modulePx * (m_driverTeeth / 2.0);
    double r2 = modulePx * (m_drivenTeeth / 2.0);

    const double maxSingleR = availH * 0.42;
    const double largestR = std::max(r1, r2);
    if (largestR > maxSingleR && largestR > 0.0) {
        const double scale = maxSingleR / largestR;
        r1 *= scale;
        r2 *= scale;
    }

    r1 = std::max(22.0, r1);
    r2 = std::max(22.0, r2);

    const double centerDist = r1 + r2;
    const double midY = height() * 0.44;
    const double startX = (width() - centerDist) * 0.5;

    const QPointF c1(startX + r1, midY);
    const QPointF c2(startX + r1 + centerDist, midY);

    // Align driven gear phase so teeth mesh cleanly at pitch point
    const double meshOffset = M_PI + (M_PI / std::max(5, m_drivenTeeth));
    const double drivenDrawAngle = m_drivenAngle + meshOffset;

    drawGear(painter, c1, r1, m_driverTeeth, m_driverAngle,
             QColor("#1D4ED8"), QColor("#7DD3FC"), "DRIVER GEAR (T1)");

    drawGear(painter, c2, r2, m_drivenTeeth, drivenDrawAngle,
             QColor("#0284C7"), QColor("#BAE6FD"), "DRIVEN GEAR (T2)");
}

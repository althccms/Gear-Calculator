#ifndef GEARVISUALIZERWIDGET_H
#define GEARVISUALIZERWIDGET_H

#include <QWidget>
#include <QTimer>

class GearVisualizerWidget : public QWidget {
    Q_OBJECT
public:
    explicit GearVisualizerWidget(QWidget* parent = nullptr);

    void setGearParameters(int driverTeeth, int drivenTeeth, double driverRpm, double drivenRpm, bool animate);
    void resetVisualization();
protected:
    void paintEvent(QPaintEvent* event) override;
private slots:
    void onTick();

private:
    void drawGear(QPainter& painter, const QPointF& center, double pitchRadius, int teeth,
                  double angleRad, const QColor& bodyColor, const QColor& rimColor, const QString& tag);

    int m_driverTeeth = 12;
    int m_drivenTeeth = 24;
    double m_driverRpm = 120.0;
    double m_drivenRpm = 60.0;
    double m_driverAngle = 0.0;
    double m_drivenAngle = 0.0;
    bool m_animating = false;

    QTimer m_timer;
};

#endif // GEARVISUALIZERWIDGET_H

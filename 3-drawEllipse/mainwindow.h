#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPoint>
#include <QColor>
#include <QHash>
#include <QVector>

namespace Ui {
class MainWindow;
}

enum class DrawAlgorithm {
    NONE,
    MIDPOINT,
    POLAR
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void Mouse_Pressed();
    void showMousePosition(QPoint &pos);
    void on_clear_button_clicked();
    void on_grid_spinbox_valueChanged(int arg1);

    void on_draw_ellipse_midpoint_clicked();
    void on_draw_ellipse_polar_clicked();
    void on_ea_spinbox_valueChanged(int arg1);
    void on_eb_spinbox_valueChanged(int arg1);

private:
    Ui::MainWindow *ui;

    QPoint lastPoint1, lastPoint2;
    QColor point_color, ellipse_color1, ellipse_color2;
    QHash<QPoint, QColor> history;

    QPoint mouse_pos;
    int frame_width, frame_height;
    int gap;
    int ea, eb;
    DrawAlgorithm algorithm = DrawAlgorithm::NONE;

    QPoint to_grid(QPoint real_point);
    QPoint from_grid(QPoint grid_point);
    void draw_grid();
    void fill_grid_box(QPoint point, QColor color);
    void draw_dynamic_ellipse();
};

#endif // MAINWINDOW_H

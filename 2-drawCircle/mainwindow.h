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
    CARTESIAN,
    BRESENHAM,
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

        void on_draw_circle_cartesian_clicked();
        void on_draw_circle_bres_clicked();
        void on_draw_circle_polar_clicked();
        void on_radius_spinbox_valueChanged(int arg1);

    private:
        Ui::MainWindow *ui;

        QPoint lastPoint1, lastPoint2;
        QColor point_color, circle_color1, circle_color2, circle_color3;
        QHash<QPoint, QColor> history;

        QPoint mouse_pos;
        int frame_width, frame_height;
        int gap;
        int radius;
        DrawAlgorithm algorithm = DrawAlgorithm::NONE;

        QPoint to_grid(QPoint real_point);
        QPoint from_grid(QPoint grid_point);
        void draw_grid();
        void fill_grid_box(QPoint point, QColor color);
        void draw_dynamic_circle();
};

#endif // MAINWINDOW_H

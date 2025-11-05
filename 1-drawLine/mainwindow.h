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
        void on_grid_spinbox_valueChanged(int arg1);\
        void on_draw_line_bres_clicked();
        void on_draw_line_dda_clicked();

    private:
        Ui::MainWindow *ui;

        QPoint lastPoint1, lastPoint2;
        QColor point_color, line_color1, line_color2;
        QHash<QPoint, QColor> history;

        QPoint mouse_pos;
        int frame_width, frame_height;
        int gap;

        QPoint to_grid(QPoint real_point);
        QPoint from_grid(QPoint grid_point);
        void draw_grid();
        void fill_grid_box(QPoint point, QColor color);
};

#endif // MAINWINDOW_H

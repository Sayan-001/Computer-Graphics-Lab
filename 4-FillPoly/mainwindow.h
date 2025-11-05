#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPoint>
#include<QVector>
#include<QHash>

namespace Ui {
    class MainWindow;
}

enum FillAlgorithm{
    NONE,
    FLOOD_FILL4,
    FLOOD_FILL8,
    BOUNDARY_FILL4,
    BOUNDARY_FILL8,
    SCANLINE_FILL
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
        void on_select_color_button_clicked();
        void on_gridsize_spinbox_valueChanged(int arg1);

        void on_flood_fill_button_clicked();
        void on_flood_fill8_button_clicked();
        void on_Boundary_fill_button_clicked();
        void on_boundary_fill8_button_clicked();
        void on_scanline_fill_button_clicked();
        void on_polygon_drawing_button_clicked();
        void on_select_seed_button_clicked();

    private:
        Ui::MainWindow *ui;
        QColor line_color, fill_color, axis_color;

        QPoint mouse_pos, lastpoint1, lastpoint2;
        int frame_width, frame_height;
        int gap;
        QPoint seed_point;
        bool drawing_polygon = false;
        FillAlgorithm fill_algorithm = FillAlgorithm::NONE;

        QHash<QPoint, QColor> history;
        QVector<QPoint> vertices, axis;

        QPoint to_grid(QPoint real_point);
        QPoint from_grid(QPoint grid_point);
        void draw_grid();
        void fill_grid_box(QPoint point, QColor color);
        void draw_line(QPoint end1, QPoint end2);
        void fill();
};

#endif // MAINWINDOW_H

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPoint>
#include<unordered_map>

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
    void on_gridsize_spinbox_valueChanged(int arg1);

    void on_select_p1_button_clicked();
    void on_select_p2_button_clicked();
    void on_select_p3_button_clicked();
    void on_select_p4_button_clicked();
    void on_draw_curve_button_clicked();

private:
    Ui::MainWindow *ui;
    void addPoint(int x, int y);
    void draw_grid_and_axes(QPainter& painter);
    void repaint_canvas();
    void fill_grid_box(int x, int y, QColor c);
    QPoint to_grid(int curr_x, int curr_y);
    QPoint from_grid(int grid_x, int grid_y);

    QPoint last_point;
    QPoint p1, p2, p3, p4;
    QColor line_color, fill_color, axis_color;

    QPoint mouse_pos;
    int frame_width, frame_height;
    int gap;

    struct pair_hash {
        template <class T1, class T2>
        std::size_t operator () (const std::pair<T1,T2> &p) const {
            auto h1 = std::hash<T1>{}(p.first);
            auto h2 = std::hash<T2>{}(p.second);
            return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
        }
    };

    std::unordered_map<std::pair<int, int>, QColor, pair_hash> history;
    std::vector<QPoint> vertices;
};

#endif // MAINWINDOW_H

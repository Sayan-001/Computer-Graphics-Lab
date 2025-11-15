#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPoint>
#include<QHash>
#include<QVector>

struct Vector3 {
    double data[3];

    Vector3() {
        data[0] = 0.0;
        data[1] = 0.0;
        data[2] = 0.0;
    }
};

struct Matrix3x3 {
    double data[3][3];

    Matrix3x3() {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if(i != j) data[i][j] = 0.0;
                else data[i][j] = 1.0;
            }
        }
    }

    Matrix3x3 operator*(const Matrix3x3& other) const {
        Matrix3x3 result;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                for (int k = 0; k < 3; ++k) {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    Vector3 operator*(const Vector3& other) const {
        Vector3 result;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                result.data[i] += data[i][j] * other.data[j];
            }
        }
        return result;
    }
};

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
    void on_draw_polygon_button_clicked();

    void on_translate_button_clicked();
    void on_rotate_button_clicked();
    void on_scale_button_clicked();
    void on_shear_button_clicked();
    void on_reflect_x_button_clicked();
    void on_reflect_y_button_clicked();
    void on_select_point_button_clicked();
    void on_select_line_button_clicked();
    void on_arbitrary_rotate_button_clicked();
    void on_arbitrary_reflect_button_clicked();

    void on_translation_x_spinbox_valueChanged(int arg1);
    void on_translation_y_spinbox_valueChanged(int arg1);
    void on_rotate_angle_spinbox_valueChanged(int arg1);
    void on_scale_x_spinbox_valueChanged(double arg1);
    void on_scale_y_spinbox_valueChanged(double arg1);
    void on_shear_x_spinbox_valueChanged(double arg1);
    void on_shear_y_spinbox_valueChanged(double arg1);
    void on_arbitrary_rotation_angle_spinbox_valueChanged(int arg1);

private:
    Ui::MainWindow *ui;
    void draw_grid();
    void drawline(QPoint point1, QPoint point2);
    QPoint to_grid(QPoint curr_point);
    QPoint from_grid(QPoint grid_point);
    void fill_grid_box(QPoint mid, QColor c);

    QPoint lastPoint1, lastPoint2;
    QPoint mirror_point1, mirror_point2;
    QColor line_color, axis_color;

    QPoint mouse_pos;
    int frame_width, frame_height;
    int gap;
    int trans_x, trans_y;
    int rot_angle;
    double sx, sy;
    double hx, hy;

    QPoint arb_rot_point;
    int arb_rot_angle;

    QHash<QPoint, QColor> history;

    bool drawing_polygon = false;
    QVector<QPoint> vertices;
};

#endif // MAINWINDOW_H

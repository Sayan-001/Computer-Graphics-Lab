#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPixmap>
#include <QImage>
#include <QPainter>
#include <QDebug>
#include <cmath>
#include <algorithm>
#include <QColorDialog>

#define PI 3.1415926
#define MAX 500

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    lastPoint1 = lastPoint2 = QPoint(MAX, MAX);

    frame_width = ui->frame->width();
    frame_height = ui->frame->height();

    QPixmap pix(frame_width, frame_height);
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);

    line_color = QColor(0, 0, 0);
    axis_color = QColor(122, 113, 113);
    gap = 10;
    trans_x = 0;
    trans_y = 0;
    rot_angle = 90;
    sx = 1.0;
    sy = 1.0;
    hx = 0.0;
    hy = 0.0;
    arb_rot_angle = 90;
    arb_rot_point = QPoint(MAX, MAX);
    mirror_point1 = mirror_point2 = QPoint(MAX, MAX);
    draw_grid();

    connect(ui->frame, SIGNAL(Mouse_Pos()), this, SLOT(Mouse_Pressed()));
    connect(ui->frame, SIGNAL(sendMousePosition(QPoint&)), this, SLOT(showMousePosition(QPoint&)));
}

MainWindow::~MainWindow()
{
    delete ui;
}

QPoint MainWindow::to_grid(QPoint curr_point){
    double rel_x = curr_point.x() - frame_width/2, rel_y = curr_point.y() - frame_height/2;
    rel_x /= (double)gap, rel_y /= (double)gap;

    return QPoint((int)round(rel_x), (int)round(rel_y));
}

QPoint MainWindow::from_grid(QPoint grid_point) {
    double rel_x = grid_point.x() * gap;
    double rel_y = grid_point.y() * gap;

    int curr_x = rel_x + frame_width/2;
    int curr_y = rel_y + frame_height/2;

    return QPoint(curr_x, curr_y);
}

void MainWindow::showMousePosition(QPoint &pos)
{
    mouse_pos = pos;
    QPoint p = to_grid(mouse_pos);
    ui->mouse_movement->setText("Current: X : " + QString::number(p.x()) + ", Y : " + QString::number(p.y()));
}

void MainWindow::Mouse_Pressed()
{
    lastPoint1 = lastPoint2;
    lastPoint2 = to_grid(mouse_pos);
    fill_grid_box(lastPoint2, line_color);

    if(drawing_polygon){
        if(lastPoint1 != QPoint(MAX, MAX)) {
            drawline(lastPoint1, lastPoint2);
            if(vertices.empty()){
                vertices.push_back(lastPoint1);
            }
            vertices.push_back(lastPoint2);
        } else {
            vertices.push_back(lastPoint2);
        }
    }
}

void MainWindow::on_clear_button_clicked()
{
    QPixmap pix(ui->frame->width(), ui->frame->height());
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    draw_grid();
    history.clear();
    vertices.clear();
    lastPoint1 = lastPoint2 = QPoint(MAX, MAX);
    arb_rot_point = QPoint(MAX, MAX);
    mirror_point1 = mirror_point2 = QPoint(MAX, MAX);
    drawing_polygon = false;
    ui->draw_polygon_button->setText("Draw Polygon");
}

void MainWindow::fill_grid_box(QPoint p, QColor c) {
    history[p] = c;
    QPoint mid = from_grid(p);
    int mid_x = mid.x(), mid_y = mid.y();

    if (mid_x + gap/2 < 0 || mid_x - gap/2 > frame_width || mid_y + gap/2 < 0 || mid_y - gap/2 > frame_height) return;

    QPixmap pm = ui->frame->pixmap();
    if (pm.isNull()) return;

    QPainter painter(&pm);
    painter.setPen(Qt::NoPen);
    painter.setBrush(c);
    QRect rect(mid_x - gap/2, mid_y - gap/2, gap, gap);
    painter.drawRect(rect);

    painter.end();
    ui->frame->setPixmap(pm);
}

void MainWindow::on_gridsize_spinbox_valueChanged(int arg1)
{
    gap = arg1;
    QPixmap pix(ui->frame->width(), ui->frame->height());
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    draw_grid();

    for(QPoint p: history.keys()){
        fill_grid_box(p, history.value(p));
    }
}

void MainWindow::on_translation_x_spinbox_valueChanged(int arg1)
{
    trans_x = arg1;
}

void MainWindow::on_translation_y_spinbox_valueChanged(int arg1)
{
    trans_y = arg1;
}

void MainWindow::on_rotate_angle_spinbox_valueChanged(int arg1)
{
    rot_angle = arg1;
}

void MainWindow::on_scale_x_spinbox_valueChanged(double arg1)
{
    sx = arg1;
}

void MainWindow::on_scale_y_spinbox_valueChanged(double arg1)
{
    sy = arg1;
}

void MainWindow::on_shear_x_spinbox_valueChanged(double arg1)
{
    hx = arg1;
}

void MainWindow::on_shear_y_spinbox_valueChanged(double arg1)
{
    hy = arg1;
}

void MainWindow::on_arbitrary_rotation_angle_spinbox_valueChanged(int arg1)
{
    arb_rot_angle = arg1;
}

void MainWindow::draw_grid()
{
    QPixmap pm = ui->frame->pixmap();
    if (pm.isNull()) return;
    QPainter painter(&pm);
    painter.setPen(QPen(Qt::lightGray, 1));
    for(int i=frame_width/2-gap/2; i>=0; i-=gap){
        painter.drawLine(QPoint(i,0), QPoint(i,500));
    }
    for(int i=frame_width/2+gap/2; i<=frame_width; i+=gap){
        painter.drawLine(QPoint(i,0), QPoint(i,500));
    }
    for(int i=frame_height/2-gap/2; i>=0; i-=gap){
        painter.drawLine(QPoint(0,i), QPoint(500,i));
    }
    for(int i=frame_height/2+gap/2; i<=frame_height; i+=gap){
        painter.drawLine(QPoint(0,i), QPoint(500,i));
    }
    painter.setPen(Qt::NoPen);
    painter.setBrush(axis_color);
    QPoint axis_point = {250, 25};
    fill_grid_box(axis_point, QColor(0,0,0));
    QRect rect(axis_point.x()-gap/2, axis_point.y()-gap/2, gap, gap);
    painter.drawRect(rect);

    for(int i=0; i<=frame_width+gap; i+=gap){
        QPoint axis_point = {250, i};
        QRect rect(axis_point.x()-gap/2, axis_point.y()-gap/2, gap, gap);
        painter.drawRect(rect);
    }
    for(int i=0; i<=frame_height+gap; i+=gap){
        QPoint axis_point = {i, 250};
        QRect rect(axis_point.x()-gap/2, axis_point.y()-gap/2, gap, gap);
        painter.drawRect(rect);
    }
    painter.end();
    ui->frame->setPixmap(pm);
}


void MainWindow::drawline(QPoint point1, QPoint point2)
{
    if (point1 == QPoint(MAX, MAX) || point2 == QPoint(MAX, MAX))
        return;

    int x1 = point1.x();
    int y1 = point1.y();
    int x2 = point2.x();
    int y2 = point2.y();

    if (x1 == x2) {
        int min_y = std::min(y1, y2);
        int max_y = std::max(y1, y2);
        for (int y = min_y; y <= max_y; ++y) {
            fill_grid_box({x1, y}, line_color);
        }
    } else if (y1 == y2) {
        int min_x = std::min(x1, x2);
        int max_x = std::max(x1, x2);
        for (int x = min_x; x <= max_x; ++x) {
            fill_grid_box({x, y1}, line_color);
        }
    } else {
        int dx = abs(x2 - x1);
        int dy = abs(y2 - y1);
        int sx = (x1 < x2) ? 1 : -1;
        int sy = (y1 < y2) ? 1 : -1;
        int err = dx - dy;

        while (true) {
            fill_grid_box({x1, y1}, line_color);
            if (x1 == x2 && y1 == y2) {
                break;
            }
            int e2 = 2 * err;
            if (e2 > -dy) {
                err -= dy;
                x1 += sx;
            }
            if (e2 < dx) {
                err += dx;
                y1 += sy;
            }
        }
    }
}

void MainWindow::on_draw_polygon_button_clicked()
{
    drawing_polygon = not drawing_polygon;
    if(drawing_polygon) {
        lastPoint1 = QPoint(MAX, MAX);
        lastPoint2 = QPoint(MAX, MAX);
        vertices.clear();
        ui->draw_polygon_button->setText("Finish Polygon");
    } else {
        if(vertices.size() > 1) {
            drawline(vertices.last(), vertices.first());
        }
        if (vertices[0] == vertices.back()){
            vertices.pop_back();
        }
        ui->draw_polygon_button->setText("Draw Polygon");
    }
}

void MainWindow::on_translate_button_clicked()
{
    QVector<QPoint> transform_vertices;
    Matrix3x3 t;
    t.data[0][2] = trans_x, t.data[1][2] = trans_y;

    for(QPoint v: vertices){
        Vector3 p;
        p.data[0] = v.x(), p.data[1] = v.y(), p.data[2] = 1.0;
        Vector3 n = t * p;
        transform_vertices.push_back(QPoint(static_cast<int>(round(n.data[0])), static_cast<int>(round(n.data[1]))));
    }

    on_clear_button_clicked();
    for(int i=0; i < transform_vertices.size(); i++){
        QPoint p1 = transform_vertices[i];
        QPoint p2 = transform_vertices[(i+1) % transform_vertices.size()];
        drawline(p1, p2);
    }

    vertices = transform_vertices;
}

void MainWindow::on_rotate_button_clicked()
{
    QVector<QPoint> transform_vertices;
    double rad = (PI/180)*rot_angle;
    double cosval = std::cos(rad), sinval = std::sin(rad);
    Matrix3x3 t;

    t.data[0][0] = cosval; t.data[0][1] = -sinval;
    t.data[1][0] = sinval; t.data[1][1] = cosval;

    for(QPoint v: vertices){
        Vector3 p;
        p.data[0] = v.x(), p.data[1] = v.y(), p.data[2] = 1.0;
        Vector3 n = t * p;
        transform_vertices.push_back(QPoint(static_cast<int>(round(n.data[0])), static_cast<int>(round(n.data[1]))));
    }

    on_clear_button_clicked();
    for(int i=0; i < transform_vertices.size(); i++){
        QPoint p1 = transform_vertices[i];
        QPoint p2 = transform_vertices[(i+1) % transform_vertices.size()];
        drawline(p1, p2);
    }

    vertices = transform_vertices;
}

void MainWindow::on_scale_button_clicked()
{
    QVector<QPoint> transform_vertices;
    Matrix3x3 t;
    t.data[0][0] = sx, t.data[1][1] = sy;

    for(QPoint v: vertices){
        Vector3 p;
        p.data[0] = v.x(), p.data[1] = v.y(), p.data[2] = 1.0;
        Vector3 n = t * p;
        transform_vertices.push_back(QPoint(static_cast<int>(round(n.data[0])), static_cast<int>(round(n.data[1]))));
    }

    on_clear_button_clicked();
    for(int i=0; i < transform_vertices.size(); i++){
        QPoint p1 = transform_vertices[i];
        QPoint p2 = transform_vertices[(i+1) % transform_vertices.size()];
        drawline(p1, p2);
    }

    vertices = transform_vertices;
}

void MainWindow::on_shear_button_clicked()
{
    QVector<QPoint> transform_vertices;
    Matrix3x3 t;
    t.data[0][1] = hx, t.data[1][0] = hy;
    for(QPoint v: vertices){
        Vector3 p;
        p.data[0] = v.x(), p.data[1] = v.y(), p.data[2] = 1.0;
        Vector3 n = t * p;
        transform_vertices.push_back(QPoint(static_cast<int>(round(n.data[0])), static_cast<int>(round(n.data[1]))));
    }

    on_clear_button_clicked();
    for(int i=0; i < transform_vertices.size(); i++){
        QPoint p1 = transform_vertices[i];
        QPoint p2 = transform_vertices[(i+1) % transform_vertices.size()];
        drawline(p1, p2);
    }

    vertices = transform_vertices;
}

void MainWindow::on_reflect_x_button_clicked()
{
    QVector<QPoint> transform_vertices;
    Matrix3x3 t;
    t.data[1][1] = -1;

    for(QPoint v: vertices){
        Vector3 p;
        p.data[0] = v.x(), p.data[1] = v.y(), p.data[2] = 1.0;
        Vector3 n = t * p;
        transform_vertices.push_back(QPoint(static_cast<int>(round(n.data[0])), static_cast<int>(round(n.data[1]))));
    }

    on_clear_button_clicked();
    for(int i=0; i < transform_vertices.size(); i++){
        QPoint p1 = transform_vertices[i];
        QPoint p2 = transform_vertices[(i+1) % transform_vertices.size()];
        drawline(p1, p2);
    }

    vertices = transform_vertices;
}

void MainWindow::on_reflect_y_button_clicked()
{
    QVector<QPoint> transform_vertices;
    Matrix3x3 t;
    t.data[0][0] = -1;

    for(QPoint v: vertices){
        Vector3 p;
        p.data[0] = v.x(), p.data[1] = v.y(), p.data[2] = 1.0;
        Vector3 n = t * p;
        transform_vertices.push_back(QPoint(static_cast<int>(round(n.data[0])), static_cast<int>(round(n.data[1]))));
    }

    on_clear_button_clicked();
    for(int i=0; i < transform_vertices.size(); i++){
        QPoint p1 = transform_vertices[i];
        QPoint p2 = transform_vertices[(i+1) % transform_vertices.size()];
        drawline(p1, p2);
    }

    vertices = transform_vertices;
}

void MainWindow::on_select_point_button_clicked()
{
    arb_rot_point = lastPoint2;
}

void MainWindow::on_select_line_button_clicked()
{
    mirror_point1 = lastPoint1;
    mirror_point2 = lastPoint2;

    drawline(mirror_point1, mirror_point2);
}

void MainWindow::on_arbitrary_rotate_button_clicked()
{
    if (arb_rot_point == QPoint(MAX, MAX)) return;

    QVector<QPoint> transform_vertices;
    Matrix3x3 t1, t2, t3;
    t1.data[0][2] = -arb_rot_point.x(), t1.data[1][2] = -arb_rot_point.y();
    double rad = (PI/180)*arb_rot_angle;
    double cosval = std::cos(rad), sinval = std::sin(rad);
    t2.data[0][0] = cosval; t2.data[0][1] = -sinval;
    t2.data[1][0] = sinval; t2.data[1][1] = cosval;
    t3.data[0][2] = arb_rot_point.x(), t3.data[1][2] = arb_rot_point.y();

    for(QPoint v: vertices){
        Vector3 p;
        p.data[0] = v.x(), p.data[1] = v.y(), p.data[2] = 1.0;
        Vector3 n = t3 * (t2 * (t1 * p));
        transform_vertices.push_back(QPoint(static_cast<int>(round(n.data[0])), static_cast<int>(round(n.data[1]))));
    }

    on_clear_button_clicked();
    for(int i=0; i < transform_vertices.size(); i++){
        QPoint p1 = transform_vertices[i];
        QPoint p2 = transform_vertices[(i+1) % transform_vertices.size()];
        drawline(p1, p2);
    }

    vertices = transform_vertices;
}

void MainWindow::on_arbitrary_reflect_button_clicked()
{
    if (mirror_point1 == QPoint(MAX, MAX) || mirror_point2 == QPoint(MAX, MAX)) return;

    QVector<QPoint> transform_vertices;

    double x1 = mirror_point1.x();
    double y1 = mirror_point1.y();
    double x2 = mirror_point2.x();
    double y2 = mirror_point2.y();

    // Step 1: translate (x1,y1) to origin
    Matrix3x3 T1;
    T1.data[0][2] = -x1;
    T1.data[1][2] = -y1;

    // Step 2: rotate line onto x-axis
    double theta = std::atan2(y2 - y1, x2 - x1);
    Matrix3x3 R;
    R.data[0][0] = std::cos(theta);  R.data[0][1] = std::sin(theta);
    R.data[1][0] = -std::sin(theta); R.data[1][1] = std::cos(theta);

    // Step 3: reflection across x-axis
    Matrix3x3 M;
    M.data[1][1] = -1;

    // Step 4: rotate back
    Matrix3x3 Rinv;
    Rinv.data[0][0] = std::cos(theta);  Rinv.data[0][1] = -std::sin(theta);
    Rinv.data[1][0] = std::sin(theta);  Rinv.data[1][1] = std::cos(theta);

    // Step 5: translate back
    Matrix3x3 T1inv;
    T1inv.data[0][2] = x1;
    T1inv.data[1][2] = y1;

    for(QPoint v: vertices){
        Vector3 p;
        p.data[0] = v.x();
        p.data[1] = v.y();
        p.data[2] = 1.0;
        Vector3 n = T1inv * (Rinv * (M * (R * (T1 * p))));
        transform_vertices.push_back(QPoint(
            static_cast<int>(round(n.data[0])),
            static_cast<int>(round(n.data[1]))
            ));
    }

    on_clear_button_clicked();
    for(int i=0; i < transform_vertices.size(); i++){
        QPoint p1 = transform_vertices[i];
        QPoint p2 = transform_vertices[(i+1) % transform_vertices.size()];
        drawline(p1, p2);
    }

    vertices = transform_vertices;
}

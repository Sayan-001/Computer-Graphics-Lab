#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPixmap>
#include <QPainter>
#include<vector>
#include <QRandomGenerator>

#define MAX 100000

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    last_point = QPoint(MAX, MAX);

    frame_width = ui->frame->width();
    frame_height = ui->frame->height();

    QPixmap pix(frame_width, frame_height);
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);

    axis_color = QColor(122, 113, 113);
    gap = 10;
    repaint_canvas();

    p1 = p2 = p3 = p4 = QPoint(MAX, MAX);

    connect(ui->frame, SIGNAL(Mouse_Pos()), this, SLOT(Mouse_Pressed()));
    connect(ui->frame, SIGNAL(sendMousePosition(QPoint&)), this, SLOT(showMousePosition(QPoint&)));
}

MainWindow::~MainWindow()
{
    delete ui;
}

QPoint MainWindow::to_grid(int curr_x, int curr_y){
    double rel_x = curr_x - frame_width/2, rel_y = curr_y - frame_height/2;
    rel_x /= (double)gap, rel_y /= (double)gap;

    return QPoint((int)round(rel_x), (int)round(rel_y));
}

QPoint MainWindow::from_grid(int grid_x, int grid_y) {
    double rel_x = grid_x * gap;
    double rel_y = grid_y * gap;

    int curr_x = rel_x + frame_width/2;
    int curr_y = rel_y + frame_height/2;

    return QPoint(curr_x, curr_y);
}

void MainWindow::showMousePosition(QPoint &pos)
{
    mouse_pos = pos;
}

void MainWindow::Mouse_Pressed()
{
    int mouse_x = mouse_pos.x(), mouse_y = mouse_pos.y();
    last_point = to_grid(mouse_x, mouse_y);

    int r = QRandomGenerator::global()->bounded(256);
    int g = QRandomGenerator::global()->bounded(256);
    int b = QRandomGenerator::global()->bounded(256);
    QColor random_color(r, g, b);
    fill_grid_box(last_point.x(), last_point.y(), random_color);
}

void MainWindow::fill_grid_box(int x, int y, QColor c) {
    history[{x, y}] = c;
    QPoint mid = from_grid(x, y);
    int mid_x = mid.x(), mid_y = mid.y();

    QPixmap pm = ui->frame->pixmap();
    if (pm.isNull()) return;

    QPainter painter(&pm);
    painter.setPen(Qt::NoPen);
    painter.setBrush(c);

    QRect rect(mid_x-gap/2, mid_y-gap/2, gap, gap);
    painter.drawRect(rect);

    painter.end();
    ui->frame->setPixmap(pm);
}

void MainWindow::on_clear_button_clicked()
{
    history.clear();
    vertices.clear();
    repaint_canvas();

    p1 = p2 = p3 = p4 = QPoint(MAX, MAX);
    ui->select_p1_button->setStyleSheet("");
    ui->select_p2_button->setStyleSheet("");
    ui->select_p3_button->setStyleSheet("");
    ui->select_p4_button->setStyleSheet("");
}

void MainWindow::on_gridsize_spinbox_valueChanged(int arg1)
{
    gap = arg1;
    repaint_canvas();
}

void MainWindow::draw_grid_and_axes(QPainter &painter)
{
    painter.setPen(QPen(Qt::black, 1));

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

    QPoint p1 = to_grid(250, 250);
    QPoint mid = from_grid(p1.x(), p1.y());
    painter.drawRect(mid.x()-gap/2, mid.y()-gap/2, gap, gap);

    for(int i=0; i<=frame_width+gap; i+=gap){
        QPoint p1 = to_grid(250, i);
        mid = from_grid(p1.x(), p1.y());
        painter.drawRect(mid.x()-gap/2, mid.y()-gap/2, gap, gap);
    }

    for(int i=0; i<=frame_height+gap; i+=gap){
        QPoint p1 = to_grid(i, 250);
        mid = from_grid(p1.x(), p1.y());
        painter.drawRect(mid.x()-gap/2, mid.y()-gap/2, gap, gap);
    }
}

void MainWindow::repaint_canvas()
{
    QPixmap pm(frame_width, frame_height);
    pm.fill(Qt::white);

    QPainter painter(&pm);

    draw_grid_and_axes(painter);

    painter.setPen(Qt::NoPen);
    for(const auto& p: history) {
        QColor c = p.second;
        int grid_x = p.first.first;
        int grid_y = p.first.second;

        QPoint mid = from_grid(grid_x, grid_y);
        painter.setBrush(c);
        painter.drawRect(mid.x() - gap/2, mid.y() - gap/2, gap, gap);
    }

    painter.end();
    ui->frame->setPixmap(pm);
}

void MainWindow::on_select_p1_button_clicked()
{
    if (last_point == QPoint(MAX, MAX)) return;
    p1 = last_point;
    QColor c = history[{p1.x(), p1.y()}];

    QString style = QString("background-color: rgb(%1, %2, %3);")
                        .arg(c.red())
                        .arg(c.green())
                        .arg(c.blue());

    ui->select_p1_button->setStyleSheet(style);
}

void MainWindow::on_select_p2_button_clicked()
{
    if (last_point == QPoint(MAX, MAX)) return;
    p2 = last_point;
    QColor c = history[{p2.x(), p2.y()}];

    QString style = QString("background-color: rgb(%1, %2, %3);")
                        .arg(c.red())
                        .arg(c.green())
                        .arg(c.blue());

    ui->select_p2_button->setStyleSheet(style);
}

void MainWindow::on_select_p3_button_clicked()
{
    if (last_point == QPoint(MAX, MAX)) return;
    p3 = last_point;
    QColor c = history[{p3.x(), p3.y()}];

    QString style = QString("background-color: rgb(%1, %2, %3);")
                        .arg(c.red())
                        .arg(c.green())
                        .arg(c.blue());

    ui->select_p3_button->setStyleSheet(style);
}

void MainWindow::on_select_p4_button_clicked()
{
    if (last_point == QPoint(MAX, MAX)) return;
    p4 = last_point;
    QColor c = history[{p4.x(), p4.y()}];

    QString style = QString("background-color: rgb(%1, %2, %3);")
                        .arg(c.red())
                        .arg(c.green())
                        .arg(c.blue());

    ui->select_p4_button->setStyleSheet(style);
}

void MainWindow::on_draw_curve_button_clicked()
{
    if (p1 == QPoint(MAX, MAX) or p2 == QPoint(MAX, MAX) or p3 == QPoint(MAX, MAX) or p4 == QPoint(MAX, MAX)) return;

    std::vector<QPoint> curve_points;

    int r = QRandomGenerator::global()->bounded(256);
    int g = QRandomGenerator::global()->bounded(256);
    int b = QRandomGenerator::global()->bounded(256);
    QColor curve_color(r, g, b);

    int num_steps = 1000;

    for (int i = 0; i <= num_steps; ++i) {
        double t = (double)i / num_steps;
        double one_minus_t = 1.0 - t;

        double b0 = one_minus_t * one_minus_t * one_minus_t;
        double b1 = 3 * one_minus_t * one_minus_t * t;
        double b2 = 3 * one_minus_t * t * t;
        double b3 = t * t * t;

        double x = b0 * p1.x() + b1 * p2.x() + b2 * p3.x() + b3 * p4.x();
        double y = b0 * p1.y() + b1 * p2.y() + b2 * p3.y() + b3 * p4.y();

        QPoint grid_point((int)std::round(x), (int)std::round(y));

        if (curve_points.empty() || curve_points.back() != grid_point) {
            curve_points.push_back(grid_point);
        }
    }

    for(const auto& p: curve_points) fill_grid_box(p.x(), p.y(), curve_color);
}


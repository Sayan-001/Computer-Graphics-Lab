#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPixmap>
#include <QPainter>
#include <chrono>
#include <QTimer>

#define MAX 500

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    lastPoint1 = QPoint(MAX, MAX);
    lastPoint2 = QPoint(MAX, MAX);
    gap = 20;

    frame_width = ui->frame->width();
    frame_height = ui->frame->height();

    QPixmap pix(frame_width, frame_height);
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);

    point_color = QColor(0, 204, 0);
    line_color1 = QColor(153, 0, 76);
    line_color2 = QColor(255, 153, 51);
    draw_grid();

    connect(ui->frame, SIGNAL(Mouse_Pos()), this, SLOT(Mouse_Pressed()));
    connect(ui->frame, SIGNAL(sendMousePosition(QPoint&)), this, SLOT(showMousePosition(QPoint&)));
}

MainWindow::~MainWindow()
{
    delete ui;
}

QPoint MainWindow::to_grid(QPoint real_point){
    double rel_x = real_point.x() - frame_width/2, rel_y = real_point.y() - frame_height/2;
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
    mouse_pos = QPoint(pos);
    QPoint p = to_grid(pos);
    ui->mouse_movement->setText("Current: X : " + QString::number(p.x()) + ", Y : " + QString::number(p.y()));
}

void MainWindow::Mouse_Pressed()
{
    lastPoint1 = lastPoint2;
    lastPoint2 = to_grid(mouse_pos);
    fill_grid_box(lastPoint2, point_color);

    ui->last1->setText("Last Point 1: X : " + QString::number(lastPoint1.x()) + ", Y : " + QString::number(lastPoint1.y()));
    ui->last2->setText("Last Point 2: X : " + QString::number(lastPoint2.x()) + ", Y : " + QString::number(lastPoint2.y()));
}

void MainWindow::on_clear_button_clicked()
{
    QPixmap pix(ui->frame->width(), ui->frame->height());
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    draw_grid();
    history.clear();
    ui->dda_time_label->setText(QString("Time: %1 us").arg(0));
    ui->bres_time_label->setText(QString("Time: %1 us").arg(0));
    ui->bres_point_label->setText(QString("Points: %1").arg(0));
    ui->dda_point_label->setText(QString("Points: %1").arg(0));
}

void MainWindow::fill_grid_box(QPoint point, QColor color) {
    QPixmap pm = ui->frame->pixmap();
    if (pm.isNull()) return;

    history[point] = color;
    QPoint mid = from_grid(point);

    QPainter painter(&pm);
    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    QRect rect(mid.x()-gap/2, mid.y()-gap/2, gap, gap);
    painter.drawRect(rect);

    painter.end();
    ui->frame->setPixmap(pm);
}

void MainWindow::draw_grid()
{
    QPixmap pm = ui->frame->pixmap();
    QPainter painter(&pm);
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

    painter.end();
    ui->frame->setPixmap(pm);

    QPoint p1 = to_grid({250, 250});
    fill_grid_box(p1, QColor(0,0,0));

    for(int i=0; i<=frame_width+gap; i+=gap){
        QPoint p1 = to_grid({250, i});
        fill_grid_box(p1, QColor(0,0,0));
    }

    for(int i=0; i<=frame_height+gap; i+=gap){
        QPoint p1 = to_grid({i, 250});
        fill_grid_box(p1, QColor(0,0,0));
    }
}

void MainWindow::on_draw_line_bres_clicked()
{
    QVector<QPoint> points;
    if (lastPoint1 == QPoint(MAX, MAX) || lastPoint2 == QPoint(MAX, MAX)) return;

    auto start = std::chrono::high_resolution_clock::now();

    int x1 = lastPoint1.x();
    int y1 = lastPoint1.y();
    int x2 = lastPoint2.x();
    int y2 = lastPoint2.y();

    if (x1 == x2) {
        int min_y = std::min(y1, y2);
        int max_y = std::max(y1, y2);
        for (int y = min_y; y <= max_y; ++y) {
            points.push_back({x1, y});
        }
    } else if (y1 == y2) {
        int min_x = std::min(x1, x2);
        int max_x = std::max(x1, x2);
        for (int x = min_x; x <= max_x; ++x) {
            points.push_back({x, y1});
        }
    } else {
        int dx = abs(x2 - x1);
        int dy = abs(y2 - y1);
        int sx = (x1 < x2) ? 1 : -1;
        int sy = (y1 < y2) ? 1 : -1;
        int err = dx - dy;

        while (true) {
            points.push_back({x1, y1});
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

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    ui->bres_time_label->setText(QString("Time: %1 us").arg(duration.count()));
    ui->bres_point_label->setText(QString("Point: %1 ").arg(points.size()));

    for (const auto& p : points){
        fill_grid_box(p, line_color1);
        QEventLoop loop;
        QTimer::singleShot(50, &loop, &QEventLoop::quit);
        loop.exec();
    }
}

void MainWindow::on_draw_line_dda_clicked()
{
    QVector<QPoint> points;
    if (lastPoint1 == QPoint(MAX, MAX) || lastPoint2 == QPoint(MAX, MAX)) return;

    auto start = std::chrono::high_resolution_clock::now();

    float x1 = lastPoint1.x();
    float y1 = lastPoint1.y();
    float x2 = lastPoint2.x();
    float y2 = lastPoint2.y();

    if (x1 == x2) {
        int min_y = std::min(y1, y2);
        int max_y = std::max(y1, y2);
        for (int y = min_y; y <= max_y; ++y) {
            points.push_back({static_cast<int>(std::round(x1)), static_cast<int>(std::round(y))});
        }
    } else if (y1 == y2) {
        int min_x = std::min(x1, x2);
        int max_x = std::max(x1, x2);
        for (int x = min_x; x <= max_x; ++x) {
            points.push_back({static_cast<int>(std::round(x)), static_cast<int>(std::round(y1))});
        }
    } else {
        float dx = x2 - x1;
        float dy = y2 - y1;
        float steps = std::max(abs(dx), abs(dy));

        float x_inc = dx / steps;
        float y_inc = dy / steps;

        for (int j = 0; j <= steps; ++j) {
            points.push_back({static_cast<int>(std::round(x1)), static_cast<int>(std::round(y1))});
            x1 += x_inc;
            y1 += y_inc;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    ui->dda_time_label->setText(QString("Time: %1 us").arg(duration.count()));
    ui->dda_point_label->setText(QString("Point: %1 ").arg(points.size()));

    for (const auto& p : points){
        fill_grid_box(p, line_color2);
        QEventLoop loop;
        QTimer::singleShot(50, &loop, &QEventLoop::quit);
        loop.exec();
    }
}

void MainWindow::on_grid_spinbox_valueChanged(int arg1)
{
    gap = arg1;
    QPixmap pix(ui->frame->width(), ui->frame->height());
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    draw_grid();

    for(auto point: history.keys()){
        fill_grid_box(point, history.value(point));
    }
}

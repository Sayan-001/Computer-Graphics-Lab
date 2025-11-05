#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPixmap>
#include <QPainter>
#include<chrono>
#include<QTimer>

#define PI 3.14159265359
#define MAX 500

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    lastPoint1 = QPoint(MAX, MAX);
    lastPoint2 = QPoint(MAX, MAX);

    frame_width = ui->frame->width();
    frame_height = ui->frame->height();

    QPixmap pix(frame_width, frame_height);
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);

    point_color = QColor(153, 0, 76);
    circle_color1 = QColor(255, 153, 51);
    circle_color2 = QColor(0, 204, 0);
    circle_color3 = QColor(153, 153, 255);

    gap = 20;
    radius = 10;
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

    algorithm = DrawAlgorithm::NONE;

    ui->circle_bres_time_label->setText(QString("Time: %1 us").arg(0));
    ui->circle_polar_time_label->setText(QString("Time: %1 us").arg(0));
    ui->circle_cartesian_time_label->setText(QString("Time: %1 us").arg(0));
    ui->circle_cartesian_point_label->setText(QString("Points: %1").arg(0));
    ui->circle_bres_point_label->setText(QString("Points: %1").arg(0));
    ui->circle_polar_point_label->setText(QString("Points: %1").arg(0));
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

void MainWindow::draw_dynamic_circle()
{
    if (algorithm == DrawAlgorithm::NONE || lastPoint2 == QPoint(MAX, MAX)) {
        return;
    }

    QPixmap pix(ui->frame->width(), ui->frame->height());
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    draw_grid();
    history.clear();

    fill_grid_box(lastPoint2, point_color);

    QVector<QPoint> points;
    QColor curr_color;
    auto start = std::chrono::high_resolution_clock::now();

    int xc = lastPoint2.x();
    int yc = lastPoint2.y();

    auto push_points = [&](int xc, int yc, int x, int y) {
        points.push_back({xc + x, yc + y});
        points.push_back({xc - x, yc + y});
        points.push_back({xc + x, yc - y});
        points.push_back({xc - x, yc - y});
        points.push_back({xc + y, yc + x});
        points.push_back({xc - y, yc + x});
        points.push_back({xc + y, yc - x});
        points.push_back({xc - y, yc - x});
    };

    switch (algorithm) {
        case DrawAlgorithm::CARTESIAN:
        {
            int x = 0;
            while(true){
                int y =  static_cast<int>(std::round(std::sqrt((float)radius*radius - (float)x*x)));
                if (x > y) break;
                push_points(xc, yc, x, y);
                x++;
            }
            curr_color = circle_color1;
            break;
        }
        case DrawAlgorithm::BRESENHAM:
        {
            int x = 0;
            int y = radius;
            int p = 1 - radius;
            push_points(xc, yc, x, y);
            while (y >= x) {
                x++;
                if (p < 0) {
                    p = p + 2*x + 1;
                } else {
                    y--;
                    p = p + 2*x + 1 - 2*y;
                }
                push_points(xc, yc, x, y);
            }
            curr_color = circle_color2;
            break;
        }
        case DrawAlgorithm::POLAR:
        {
            float step = 1 / (float)radius;
            for(float i=0; i <= 45; i += step){
                float rad = i * (PI / 180.0f);
                int x = static_cast<int>(std::round(radius * std::cos(rad)));
                int y = static_cast<int>(std::round(radius * std::sin(rad)));
                push_points(xc, yc, x, y);
            }
            curr_color = circle_color3;
            break;
        }
        case DrawAlgorithm::NONE:
            return;
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    if (algorithm == DrawAlgorithm::CARTESIAN) {
        ui->circle_cartesian_time_label->setText(QString("Time: %1 us").arg(duration.count()));
        ui->circle_cartesian_point_label->setText(QString("Points: %1").arg(points.size()));
    } else if (algorithm == DrawAlgorithm::BRESENHAM) {
        ui->circle_bres_time_label->setText(QString("Time: %1 us").arg(duration.count()));
        ui->circle_bres_point_label->setText(QString("Points: %1").arg(points.size()));
    } else if (algorithm == DrawAlgorithm::POLAR) {
        ui->circle_polar_time_label->setText(QString("Time: %1 us").arg(duration.count()));
        ui->circle_polar_point_label->setText(QString("Points: %1").arg(points.size()));
    }

    for (int i = 0; i < (int)points.size(); i++) {
        fill_grid_box(points[i], curr_color);
    }
}

void MainWindow::on_draw_circle_cartesian_clicked()
{
    algorithm = DrawAlgorithm::CARTESIAN;
    draw_dynamic_circle();
}

void MainWindow::on_draw_circle_bres_clicked()
{
    algorithm = DrawAlgorithm::BRESENHAM;
    draw_dynamic_circle();
}

void MainWindow::on_draw_circle_polar_clicked()
{
    algorithm = DrawAlgorithm::POLAR;
    draw_dynamic_circle();
}

void MainWindow::on_radius_spinbox_valueChanged(int arg1)
{
    radius = arg1;
    draw_dynamic_circle();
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

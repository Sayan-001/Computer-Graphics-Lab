#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPixmap>
#include <QPainter>
#include <QTimer>
#include <QColorDialog>
#include <QStack>

#define MAX 500

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    frame_width = ui->frame->width();
    frame_height = ui->frame->height();
    QPixmap pix(frame_width, frame_height);
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    lastpoint1 = lastpoint2 = seed_point = QPoint(MAX, MAX);
    line_color = QColor(0, 0, 0);
    fill_color = QColor(0, 153, 153);
    axis_color = QColor(122, 113, 113);
    gap = 20;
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
    mouse_pos = to_grid(pos);
    ui->mouse_movement->setText("Current: X : " + QString::number(mouse_pos.x()) + ", Y : " + QString::number(mouse_pos.y()));
}
void MainWindow::Mouse_Pressed()
{
    lastpoint1 = lastpoint2;
    lastpoint2 = mouse_pos;
    fill_grid_box(lastpoint2, fill_color);
    if (drawing_polygon and lastpoint1 != QPoint(MAX, MAX) and lastpoint2 != QPoint(MAX, MAX)){
        draw_line(lastpoint1, lastpoint2);
        if(vertices.empty()){
            vertices.push_back(lastpoint1);
            vertices.push_back(lastpoint2);
        }
        else{
            vertices.push_back(lastpoint2);
        }
    }
}
void MainWindow::on_clear_button_clicked()
{
    QPixmap pix(ui->frame->width(), ui->frame->height());
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    axis.clear();
    history.clear();
    vertices.clear();
    lastpoint1 = lastpoint2 = seed_point = QPoint(MAX, MAX);
    ui->select_seed_button->setText(QString("Select Seed"));
    draw_grid();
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
    if (pm.isNull()) return;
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
    painter.setPen(Qt::NoPen);
    painter.setBrush(axis_color);
    QPoint axis_point = {250, 25};
    fill_grid_box(axis_point, QColor(0,0,0));
    QRect rect(axis_point.x()-gap/2, axis_point.y()-gap/2, gap, gap);
    painter.drawRect(rect);
    axis.push_back(to_grid(axis_point));

    for(int i=0; i<=frame_width+gap; i+=gap){
        QPoint axis_point = {250, i};
        QRect rect(axis_point.x()-gap/2, axis_point.y()-gap/2, gap, gap);
        painter.drawRect(rect);
        axis.push_back(to_grid(axis_point));
    }
    for(int i=0; i<=frame_height+gap; i+=gap){
        QPoint axis_point = {i, 250};
        QRect rect(axis_point.x()-gap/2, axis_point.y()-gap/2, gap, gap);
        painter.drawRect(rect);
        axis.push_back(to_grid(axis_point));
    }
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
    for(QPoint &point: history.keys()){
        fill_grid_box(point, history.value(point));
    }
}
void MainWindow::draw_line(QPoint end1, QPoint end2)
{
    int x1 = end1.x();
    int y1 = end1.y();
    int x2 = end2.x();
    int y2 = end2.y();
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
void MainWindow::on_select_color_button_clicked()
{
    QColor initialColor = fill_color;
    QColor newColor = QColorDialog::getColor(initialColor, this, "Select a Color");
    if (newColor.isValid())
    {
        fill_color = newColor;
    }
}
void MainWindow::on_polygon_drawing_button_clicked()
{
    if(not drawing_polygon){
        drawing_polygon = true;
        vertices.clear();
        on_clear_button_clicked();
        draw_grid();
        ui->polygon_drawing_button->setText(QString("End Polygon Drawing"));
    }
    else{
        if (vertices.size() < 3) return;
        drawing_polygon = false;
        if(vertices[0] != vertices.back()){
            draw_line(vertices[0], vertices.back());
        }
        else{
            vertices.pop_back();
        }
        ui->polygon_drawing_button->setText(QString("Start Polygon Drawing"));
    }
}

void MainWindow::fill(){
    if (vertices.size() < 3) return;

    QVector<QPoint> directions4 = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};
    QVector<QPoint> directions8 = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

    switch(fill_algorithm){
    case(FillAlgorithm::FLOOD_FILL4):
    case(FillAlgorithm::FLOOD_FILL8):{
        if (seed_point == QPoint(MAX, MAX)) break;
        QStack<QPoint> stack;
        QVector<QPoint>& directions = (fill_algorithm == FillAlgorithm::FLOOD_FILL4) ? directions4 : directions8;
        stack.push(seed_point);
        while (!stack.empty()) {
            QPoint p = stack.pop();
            QEventLoop loop;
            QTimer::singleShot(10, &loop, &QEventLoop::quit);
            loop.exec();
            fill_grid_box(p, fill_color);
            for (const auto& dir : directions) {
                QPoint new_p = {p.x() + dir.x(), p.y() + dir.y()};
                if(history.find(new_p) == history.end() and not axis.contains(new_p)) stack.push(new_p);
            }
        }
        break;
    }
    case(FillAlgorithm::BOUNDARY_FILL4):
    case(FillAlgorithm::BOUNDARY_FILL8):{
        if (seed_point == QPoint(MAX, MAX)) break;
        QStack<QPoint> stack;
        QVector<QPoint>& directions = (fill_algorithm == FillAlgorithm::BOUNDARY_FILL4) ? directions4 : directions8;
        stack.push(seed_point);
        while (!stack.empty()) {
            QPoint p = stack.pop();
            QEventLoop loop;
            QTimer::singleShot(10, &loop, &QEventLoop::quit);
            loop.exec();
            fill_grid_box(p, fill_color);
            for (const auto& dir : directions) {
                QPoint new_p = {p.x() + dir.x(), p.y() + dir.y()};
                if(history.find(new_p) != history.end() and (history[new_p] == line_color || history[new_p] == fill_color)) continue;
                stack.push(new_p);
            }
        }
        break;
    }
    case(FillAlgorithm::SCANLINE_FILL):{
        std::map<int, QVector<double>> edge_table;
        for (int i = 0; i < vertices.size(); ++i) {
            const auto& p1 = vertices[i];
            const auto& p2 = vertices[(i + 1) % vertices.size()];
            if (p1.y() == p2.y()) {
                continue;
            }
            int start_y = std::min(p1.y(), p2.y());
            int end_y = std::max(p1.y(), p2.y());
            double inv_slope = static_cast<double>(p2.x() - p1.x()) / (p2.y() - p1.y());
            for (int y = start_y; y < end_y; ++y) {
                double x_intersection = p1.x() + (y - p1.y()) * inv_slope;
                edge_table[y].push_back(x_intersection);
            }
        }
        for (auto& entry : edge_table) {
            int y = entry.first;
            auto& intersections = entry.second;
            std::sort(intersections.begin(), intersections.end());
            for (int i = 0; i + 1 < intersections.size(); i += 2) {
                int start_x = static_cast<int>(std::ceil(intersections[i]));
                int end_x   = static_cast<int>(std::floor(intersections[i + 1]));
                for (int x = start_x; x <= end_x; ++x) {
                    if (history.find({x, y}) == history.end() or history[{x, y}] != line_color){
                        QEventLoop loop;
                        QTimer::singleShot(10, &loop, &QEventLoop::quit);
                        loop.exec();
                        fill_grid_box({x, y}, fill_color);
                    }
                }
            }
        }
        break;
    }
    case(FillAlgorithm::NONE):{
        break;
    }
    }
}

void MainWindow::on_flood_fill_button_clicked()
{
    fill_algorithm = FillAlgorithm::FLOOD_FILL4;
    fill();
}
void MainWindow::on_Boundary_fill_button_clicked()
{
    fill_algorithm = FillAlgorithm::BOUNDARY_FILL4;
    fill();
}
void MainWindow::on_scanline_fill_button_clicked()
{
    fill_algorithm = FillAlgorithm::SCANLINE_FILL;
    fill();
}
void MainWindow::on_flood_fill8_button_clicked()
{
    fill_algorithm = FillAlgorithm::FLOOD_FILL8;
    fill();
}
void MainWindow::on_boundary_fill8_button_clicked()
{
    fill_algorithm = FillAlgorithm::BOUNDARY_FILL8;
    fill();
}

void MainWindow::on_select_seed_button_clicked()
{
    if (lastpoint2 == QPoint(MAX, MAX)) return;
    seed_point = lastpoint2;
    ui->select_seed_button->setText(QString("Seed Selected (%1, %2)").arg(seed_point.x()).arg(seed_point.y()));
}


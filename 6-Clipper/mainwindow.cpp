#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTimer>
#include <QPixmap>
#include <QImage>
#include <QPainter>
#include <QDebug>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>

#define PI 3.14159
std::vector<QPoint>l;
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

    fill1 = QColor(35,176,106);
    fill2 = QColor(255,165,0);
    fill3 = QColor(120, 120, 120);
    gap = 20;

    currentMode = DrawingPolygon;
    seedPoint = QPoint(-1,-1);

    draw_grid();

    connect(ui->frame, SIGNAL(Mouse_Pos()), this, SLOT(Mouse_Pressed()));
    connect(ui->frame, SIGNAL(sendMousePosition(QPoint&)), this, SLOT(showMousePosition(QPoint&)));
}

MainWindow::~MainWindow() {
    delete ui;
}

QPoint MainWindow::to_grid(int curr_x, int curr_y) {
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
void MainWindow::on_spinBox_valueChanged(int arg1)
{
    gap = arg1;

    QPixmap pix(ui->frame->width(), ui->frame->height());
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    draw_grid();
    for (QPoint pt : polygonPoints) {
        fill_grid_box(pt.x(), pt.y(), fill1);
    }
    if (polygonPoints.size() > 1) {
        for (int i = 1; i <(int)polygonPoints.size(); i++) {
            draw_line(polygonPoints[i-1], polygonPoints[i], QColor(53,72,87));
        }
    }
    if (polygonPoints.size() > 2) {
        draw_line(polygonPoints.back(), polygonPoints.front(), QColor(53,72,87));
    }
    if (seedPoint != QPoint(-1,-1)) {
        fill_grid_box(seedPoint.x(), seedPoint.y(), QColor(255,0,0));
    }
    if (!lines.empty()){
        for(const auto& line : lines){
            draw_line(line.first, line.second, fill3);
        }
    }
}

void MainWindow::showMousePosition(QPoint &pos) {
    sc_x = pos.x();
    sc_y = pos.y();
    QPoint p = to_grid(sc_x, sc_y);
    ui->mouse_movement->setText("Current: X : " + QString::number(p.x()) + ", Y : " + QString::number(p.y()));
}

void MainWindow::Mouse_Pressed() {
    QPoint gridPoint = to_grid(sc_x, sc_y);

    if (currentMode == DrawingPolygon) {
        polygonPoints.push_back(gridPoint);
        fill_grid_box(gridPoint.x(), gridPoint.y(), fill1);

        if (polygonPoints.size() > 1) {
            draw_line(polygonPoints[polygonPoints.size()-2], polygonPoints.back(), QColor(53, 72, 87));
        }
    }
    else if (currentMode == PickingSeed) {
        seedPoint = gridPoint;
        fill_grid_box(seedPoint.x(), seedPoint.y(), QColor(255,0,0));
        currentMode = DrawingPolygon; // back to normal
    }else if(currentMode == SelectBoundary){
        boundaryPoints.push_back(gridPoint);
        fill_grid_box(gridPoint.x(),gridPoint.y(),fill2);
        if(boundaryPoints.size()==4){
            draw_line(boundaryPoints.front(), boundaryPoints.back(),fill3);
            draw_line(boundaryPoints[1],boundaryPoints[2],fill3);
            draw_line(boundaryPoints.front(),boundaryPoints[1],fill3);
            draw_line(boundaryPoints.back(),boundaryPoints[2],fill3);
            currentMode = DrawingPolygon;
        }
    }else if(currentMode == DrawLine){
        fill_grid_box(gridPoint.x(),gridPoint.y(),fill1);
        l.push_back(gridPoint);
        if(l.size()==2){
            draw_line(l.front(),l.back(),fill3);
            lines.push_back({l.front(),l.back()});
            l.clear();
            // REMOVED: currentMode = DrawingPolygon; to allow drawing multiple lines
        }
    }
}

void MainWindow::draw_line(QPoint p1, QPoint p2, QColor color) {
    int x1 = p1.x(),y1 = p1.y(),x2 = p2.x(),y2 = p2.y();
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    bool steep = dy > dx;
    if (steep) {
        std::swap(x1, y1);
        std::swap(x2, y2);
        std::swap(dx, dy);
        std::swap(sx, sy);
    }
    int err = 2 * dy - dx;
    int y = y1;
    for (int x = x1; x != x2 + sx; x += sx) {
        if (steep) {
            set_grid_color(y, x, color);
        } else {
            set_grid_color(x, y, color);
        }

        if (err > 0) {
            y += sy;
            err -= 2 * dx;
        }
        err += 2 * dy;
    }
}
void MainWindow::fill_grid_box(int x, int y, QColor c) {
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

QColor MainWindow::get_grid_color(int x, int y) {
    QPoint mid = from_grid(x, y);
    QImage img = ui->frame->pixmap().toImage();
    return img.pixelColor(mid.x(), mid.y());
}

void MainWindow::set_grid_color(int x, int y, QColor c) {
    fill_grid_box(x, y, c);
}

void MainWindow::draw_grid() {
    QPixmap pm = ui->frame->pixmap();
    QPainter painter(&pm);
    painter.setPen(QPen(Qt::black, 1));
    for(int i=frame_width/2-gap/2; i>=0; i-=gap)
        painter.drawLine(QPoint(i,0), QPoint(i,frame_height));
    for(int i=frame_width/2+gap/2; i<=frame_width; i+=gap)
        painter.drawLine(QPoint(i,0), QPoint(i,frame_height));
    for(int i=frame_height/2-gap/2; i>=0; i-=gap)
        painter.drawLine(QPoint(0,i), QPoint(frame_width,i));
    for(int i=frame_height/2+gap/2; i<=frame_height; i+=gap)
        painter.drawLine(QPoint(0,i), QPoint(frame_width,i));

    painter.setBrush(Qt::black);
    painter.setPen(Qt::NoPen);
    int centerX = frame_width/2;
    int centerY = frame_height/2;
    for(int y=0; y<=frame_height; y+=gap) {
        QRect rect(centerX-gap/2, y-gap/2, gap, gap);
        painter.drawRect(rect);
    }
    for(int x=0; x<=frame_width; x+=gap) {
        QRect rect(x-gap/2, centerY-gap/2, gap, gap);
        painter.drawRect(rect);
    }
    painter.setPen(QPen(Qt::black, 2));
    painter.setBrush(Qt::NoBrush);
    painter.drawLine(QPoint(centerX,0), QPoint(centerX,frame_height));
    painter.drawLine(QPoint(0,centerY), QPoint(frame_width,centerY));

    painter.end();
    ui->frame->setPixmap(pm);
}


void MainWindow::closePolygonIfNeeded() {
    if (polygonPoints.size() > 2) {
        draw_line(polygonPoints.back(), polygonPoints.front(), QColor(53, 72, 87));
    }
}
void MainWindow::BoundaryFill4(int x, int y, QColor newColor, QColor edgeColor) {
    QColor current = get_grid_color(x, y);
    if (current != edgeColor && current != newColor) {
        set_grid_color(x, y, newColor);
        BoundaryFill4(x + 1, y, newColor, edgeColor);
        BoundaryFill4(x - 1, y, newColor, edgeColor);
        BoundaryFill4(x, y + 1, newColor, edgeColor);
        BoundaryFill4(x, y - 1, newColor, edgeColor);
    }
}

void MainWindow::FloodFill4(int x, int y, QColor newColor, QColor oldColor) {
    QColor current = get_grid_color(x, y);
    if (current == oldColor||current==QColor(255,255,255)) {
        set_grid_color(x, y, newColor);
        FloodFill4(x + 1, y, newColor, oldColor);
        FloodFill4(x - 1, y, newColor, oldColor);
        FloodFill4(x, y + 1, newColor, oldColor);
        FloodFill4(x, y - 1, newColor, oldColor);
    }
}


void MainWindow::buildEdgeTable(std::map<int, std::vector<Edge>> &ET) {
    for (size_t i = 0; i < polygonPoints.size(); i++) {
        QPoint p1 = polygonPoints[i];
        QPoint p2 = polygonPoints[(i + 1) % polygonPoints.size()];
        if (p1.y() == p2.y()) continue;

        int yMin = std::min(p1.y(), p2.y());
        int yMax = std::max(p1.y(), p2.y());
        float x = (p1.y() < p2.y()) ? p1.x() : p2.x();
        float slopeInv = (float)(p2.x() - p1.x()) / (float)(p2.y() - p1.y());

        ET[yMin].push_back({yMax, x, slopeInv});
    }
}


void MainWindow::scanlineFill(QColor fillColor) {
    if (polygonPoints.size() < 3) return;

    std::map<int, std::vector<Edge>> ET;
    buildEdgeTable(ET);

    int ymin = polygonPoints[0].y(), ymax = polygonPoints[0].y();
    for (auto &p : polygonPoints) {
        ymin = std::min(ymin, p.y());
        ymax = std::max(ymax, p.y());
    }

    std::vector<Edge> AET;
    for (int y = ymin; y <= ymax; y++) {
        for (auto &e : ET[y]) AET.push_back(e);
        AET.erase(std::remove_if(AET.begin(), AET.end(),
                                 [y](Edge &e){ return e.yMax == y; }),
                  AET.end());

        std::sort(AET.begin(), AET.end(),
                  [](Edge &a, Edge &b){ return a.x < b.x; });

        for (size_t i=0; i+1<AET.size(); i+=2) {
            int xStart = (int)std::ceil(AET[i].x);
            int xEnd   = (int)std::floor(AET[i+1].x);
            for (int x=xStart; x<=xEnd; x++) {
                if (get_grid_color(x,y) !=QColor(53, 72, 87))
                    set_grid_color(x, y, fillColor);
            }
        }

        for (auto &e : AET) e.x += e.slopeInv;
    }
}

void MainWindow::on_clear_clicked() {
    QPixmap pix(ui->frame->width(), ui->frame->height());
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    draw_grid();

    polygonPoints.clear();
    boundaryPoints.clear();
    lines.clear();
    seedPoint = QPoint(-1,-1);
    currentMode = DrawingPolygon;
}

void MainWindow::on_pick_seed_clicked() {
    currentMode = PickingSeed;
}

void MainWindow::on_Boundary_fill_clicked() {
    if (polygonPoints.size()>2 && seedPoint != QPoint(-1,-1)) {
        BoundaryFill4(seedPoint.x(), seedPoint.y(), QColor(14,83,155), QColor(53,72,87));
    }
}

void MainWindow::on_flood_fill_clicked() {
    if (polygonPoints.size()>2 && seedPoint != QPoint(-1,-1)) {
        QColor oldColor = get_grid_color(seedPoint.x(), seedPoint.y());
        FloodFill4(seedPoint.x(), seedPoint.y(), QColor(89,219,255), oldColor);
    }
}

void MainWindow::on_scanline_fill_clicked() {
    if (polygonPoints.size()>2) {
        scanlineFill(QColor(0,172,71));
    }
}

void MainWindow::on_close_polygon_clicked()
{
    if (polygonPoints.size() > 2) {
        draw_line(polygonPoints.back(), polygonPoints.front(), QColor(53, 72, 87));
    }
}

void MainWindow::on_draw_boundary_clicked()
{
    on_close_polygon_clicked();
    currentMode=SelectBoundary;
}
bool MainWindow::isInsideEdge(QPoint p, int edge, int xmin, int ymin, int xmax, int ymax)
{
    switch(edge) {
    case 0: return p.x() >= xmin;
    case 1: return p.x() <= xmax;
    case 2: return p.y() >= ymin;
    case 3: return p.y() <= ymax;
    }
    return false;
}

QPoint MainWindow::getIntersection(QPoint p1, QPoint p2, int edge, int xmin, int ymin, int xmax, int ymax)
{
    double x, y;
    switch(edge) {
    case 0:
        x = xmin;
        if (p2.x() - p1.x() != 0) y = p1.y() + (double)(p2.y() - p1.y()) * (xmin - p1.x()) / (p2.x() - p1.x());
        else y = p1.y();
        break;
    case 1:
        x = xmax;
        if (p2.x() - p1.x() != 0) y = p1.y() + (double)(p2.y() - p1.y()) * (xmax - p1.x()) / (p2.x() - p1.x());
        else y = p1.y();
        break;
    case 2:
        y = ymin;
        if (p2.y() - p1.y() != 0) x = p1.x() + (double)(p2.x() - p1.x()) * (ymin - p1.y()) / (p2.y() - p1.y());
        else x = p1.x();
        break;
    case 3:
        y = ymax;
        if (p2.y() - p1.y() != 0) x = p1.x() + (double)(p2.x() - p1.x()) * (ymax - p1.y()) / (p2.y() - p1.y());
        else x = p1.x();
        break;
    }
    return QPoint(round(x), round(y));
}
std::vector<QPoint> MainWindow::sutherlandHodgmanClip(const std::vector<QPoint>& polygon, int xmin, int ymin, int xmax, int ymax) {
    std::vector<QPoint> outputList = polygon;

    for (int edge = 0; edge < 4; edge++) {
        std::vector<QPoint> inputList = outputList;
        outputList.clear();
        if (inputList.empty()) {
            break;
        }

        QPoint S = inputList.back();
        for (const QPoint& P : inputList) {
            bool s_inside = isInsideEdge(S, edge, xmin, ymin, xmax, ymax);
            bool p_inside = isInsideEdge(P, edge, xmin, ymin, xmax, ymax);

            if (p_inside) {
                if (!s_inside) {
                    outputList.push_back(getIntersection(S, P, edge, xmin, ymin, xmax, ymax));
                }
                outputList.push_back(P);
            } else if (s_inside) {
                outputList.push_back(getIntersection(S, P, edge, xmin, ymin, xmax, ymax));
            }
            S = P;
        }
    }
    return outputList;
}

const int INSIDE = 0; // 0000
const int LEFT = 1;   // 0001
const int RIGHT = 2;  // 0010
const int BOTTOM = 4; // 0100
const int TOP = 8;    // 1000

int MainWindow::computeCode(int x, int y, int xmin, int ymin, int xmax, int ymax) {
    int code = INSIDE;
    if (x < xmin) code |= LEFT;
    else if (x > xmax) code |= RIGHT;
    if (y < ymin) code |= BOTTOM;
    else if (y > ymax) code |= TOP;
    return code;
}
void MainWindow::on_sh_clipping_clicked()
{

    if (polygonPoints.size() < 3 || boundaryPoints.size() != 4) {
        return;
    }

    int xmin = std::min({boundaryPoints[0].x(), boundaryPoints[1].x(), boundaryPoints[2].x(), boundaryPoints[3].x()});
    int xmax = std::max({boundaryPoints[0].x(), boundaryPoints[1].x(), boundaryPoints[2].x(), boundaryPoints[3].x()});
    int ymin = std::min({boundaryPoints[0].y(), boundaryPoints[1].y(), boundaryPoints[2].y(), boundaryPoints[3].y()});
    int ymax = std::max({boundaryPoints[0].y(), boundaryPoints[1].y(), boundaryPoints[2].y(), boundaryPoints[3].y()});

    std::vector<QPoint> clippedPolygon = sutherlandHodgmanClip(polygonPoints, xmin, ymin, xmax, ymax);

    QPixmap pix(ui->frame->width(), ui->frame->height());
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    draw_grid();

    draw_line(QPoint(xmin, ymin), QPoint(xmax, ymin), fill3);
    draw_line(QPoint(xmax, ymin), QPoint(xmax, ymax), fill3);
    draw_line(QPoint(xmax, ymax), QPoint(xmin, ymax), fill3);
    draw_line(QPoint(xmin, ymax), QPoint(xmin, ymin), fill3);

    polygonPoints = clippedPolygon; // Save the clipped polygon state

    if (!polygonPoints.empty()) {
        for (size_t i = 0; i < polygonPoints.size(); ++i) {
            draw_line(polygonPoints[i], polygonPoints[(i + 1) % polygonPoints.size()], QColor(53, 72, 87));
        }
    }
    boundaryPoints.clear();
}
void MainWindow::on_draw_line_clicked()
{
    currentMode = DrawLine;
}
void MainWindow::on_draw_polygon_clicked()
{
    currentMode = DrawingPolygon;
}
void MainWindow::on_cs_clipping_clicked()
{
    if (lines.empty() || boundaryPoints.size() != 4) {
        return; // Return if there are no lines to clip or no boundary is defined
    }

    // Determine boundary min/max from the 4 boundary points
    int xmin = std::min({boundaryPoints[0].x(), boundaryPoints[1].x(), boundaryPoints[2].x(), boundaryPoints[3].x()});
    int xmax = std::max({boundaryPoints[0].x(), boundaryPoints[1].x(), boundaryPoints[2].x(), boundaryPoints[3].x()});
    int ymin = std::min({boundaryPoints[0].y(), boundaryPoints[1].y(), boundaryPoints[2].y(), boundaryPoints[3].y()});
    int ymax = std::max({boundaryPoints[0].y(), boundaryPoints[1].y(), boundaryPoints[2].y(), boundaryPoints[3].y()});


    std::vector<std::pair<QPoint, QPoint>> clippedLines;

    // Clip each line
    for (const auto& line : lines) {
        int x1 = line.first.x(), y1 = line.first.y();
        int x2 = line.second.x(), y2 = line.second.y();

        int code1 = computeCode(x1, y1, xmin, ymin, xmax, ymax);
        int code2 = computeCode(x2, y2, xmin, ymin, xmax, ymax);
        bool accept = false;

        while (true) {
            if ((code1 | code2) == 0) { // Both endpoints inside clipping window
                accept = true;
                break;
            } else if ((code1 & code2) != 0) { // Both endpoints outside same side
                break;
            } else { // Line needs clipping
                int code_out;
                double x, y;

                code_out = (code1 != 0) ? code1 : code2;

                // Find intersection point, with division-by-zero checks
                if (code_out & TOP) {
                    if (y2 - y1 != 0) x = x1 + (double)(x2 - x1) * (ymax - y1) / (y2 - y1);
                    else x = x1;
                    y = ymax;
                } else if (code_out & BOTTOM) {
                    if (y2 - y1 != 0) x = x1 + (double)(x2 - x1) * (ymin - y1) / (y2 - y1);
                    else x = x1;
                    y = ymin;
                } else if (code_out & RIGHT) {
                    if (x2 - x1 != 0) y = y1 + (double)(y2 - y1) * (xmax - x1) / (x2 - x1);
                    else y = y1;
                    x = xmax;
                } else if (code_out & LEFT) {
                    if (x2 - x1 != 0) y = y1 + (double)(y2 - y1) * (xmin - x1) / (x2 - x1);
                    else y = y1;
                    x = xmin;
                }

                // Move outside point to intersection point
                if (code_out == code1) {
                    x1 = round(x);
                    y1 = round(y);
                    code1 = computeCode(x1, y1, xmin, ymin, xmax, ymax);
                } else {
                    x2 = round(x);
                    y2 = round(y);
                    code2 = computeCode(x2, y2, xmin, ymin, xmax, ymax);
                }
            }
        }
        if (accept) {
            clippedLines.push_back({QPoint(x1, y1), QPoint(x2, y2)});
        }
    }

    // Update state and redraw
    lines = clippedLines;
    boundaryPoints.clear();

    // Clear the canvas and redraw everything with the new state
    QPixmap pix(ui->frame->width(), ui->frame->height());
    pix.fill(Qt::white);
    ui->frame->setPixmap(pix);
    draw_grid();
    draw_line(QPoint(xmin, ymin), QPoint(xmax, ymin), fill3);
    draw_line(QPoint(xmax, ymin), QPoint(xmax, ymax), fill3);
    draw_line(QPoint(xmax, ymax), QPoint(xmin, ymax), fill3);
    draw_line(QPoint(xmin, ymax), QPoint(xmin, ymin), fill3);

    for (const auto& line : lines) {
        draw_line(line.first, line.second, fill3);
    }
}


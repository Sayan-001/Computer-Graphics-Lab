#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPoint>
#include<vector>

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

    void on_clear_clicked();

    // void on_draw_line_clicked();

    void fill_grid_box(int start_x, int start_y, QColor c);

    void on_spinBox_valueChanged(int arg1);

    void draw_grid();

    QPoint to_grid(int curr_x, int curr_y);

    QPoint from_grid(int grid_x, int grid_y);

    void draw_line(QPoint p1, QPoint p2, QColor color);

    void FloodFill4(int x, int y, QColor newColor, QColor oldColor);

    void BoundaryFill4(int x, int y, QColor newColor, QColor edgeColor);

    QColor get_grid_color(int x, int y);

    void closePolygonIfNeeded();

    void set_grid_color(int x, int y, QColor c);

    void on_Boundary_fill_clicked();

    void on_flood_fill_clicked();

    void on_pick_seed_clicked();

    void on_scanline_fill_clicked();

    // bool isBoundaryOrAxis(int x, int y, QColor newColor, QColor edgeColor);

private:
    Ui::MainWindow *ui;
    void addPoint(int x, int y);

    QPoint lastPoint1, lastPoint2;
    QColor fill1, fill2, fill3, fill4, fill5;

    int sc_x, sc_y;
    int org_x, org_y;
    int frame_width, frame_height;
    int gap;
    int radius;
    int major_axis;
    int minor_axis;
    QPoint seedPoint = QPoint(-1, -1);
    std::vector<QPoint>polygonPoints;

    struct point_info {
        int x;
        int y;
        QColor c;
    };
    struct Edge {
        int yMax;
        float x;
        float slopeInv;
    };
    enum InteractionMode {
        DrawingPolygon,
        PickingSeed,
        SelectBoundary,
        DrawLine
    };
    InteractionMode currentMode;
    std::vector<point_info> history;
    std::vector<QPoint>boundaryPoints;
    std::vector<std::pair<QPoint,QPoint>>lines;

private slots:

    void buildEdgeTable(std::map<int, std::vector<Edge>> &ET);
    void scanlineFill(QColor fillColor);
    void on_close_polygon_clicked();
    void on_draw_boundary_clicked();
    void on_cs_clipping_clicked();
    int computeCode(int x, int y, int xmin, int ymin, int xmax, int ymax);
    std::vector<QPoint>sutherlandHodgmanClip(const std::vector<QPoint>& polygon, int xmin, int ymin, int xmax, int ymax);
    QPoint getIntersection(QPoint p1, QPoint p2, int edge, int xmin, int ymin, int xmax, int ymax);
    bool isInsideEdge(QPoint p, int edge, int xmin, int ymin, int xmax, int ymax);
    void on_sh_clipping_clicked();
    void on_draw_line_clicked();
    void on_draw_polygon_clicked();

};

#endif // MAINWINDOW_H

#pragma once
#include "app_support.h"
#include "geometry/intersections.h"
class Canvas : public QWidget {
  public:
    std::vector<QPointF> points;
    std::function<void()> changed;
    std::function<void(QPainter &)> overlay;
    int limit = -1, drag = -1;
    QColor pointColor = QColor("#2563eb");
    int answer = 2;
    explicit Canvas(QWidget *parent = nullptr) : QWidget(parent) {
        setMouseTracking(true);
    }

  protected:
    void mousePressEvent(QMouseEvent *e) override {
        if (e->button() != Qt::LeftButton)
            return;
        auto p = mousePosition(e);
        drag = -1;
        for (size_t i = 0; i < points.size(); ++i)
            if (QLineF(p, points[i]).length() < 12) {
                drag = int(i);
                return;
            }
        if (limit < 0 || int(points.size()) < limit) {
            points.push_back(p);
            if (changed)
                changed();
            update();
        }
    }
    void mouseMoveEvent(QMouseEvent *e) override {
        if (drag < 0 || !(e->buttons() & Qt::LeftButton))
            return;
        auto p = mousePosition(e);
        points[size_t(drag)] = {std::clamp(p.x(), 0., double(width())),
                                std::clamp(p.y(), 0., double(height()))};
        if (changed)
            changed();
        update();
    }
    void mouseReleaseEvent(QMouseEvent *) override {
        drag = -1;
    }
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        canvasBackground(painter, rect());
        if (overlay)
            overlay(painter);
        for (size_t i = 0; i < points.size(); ++i) {
            QColor color = pointColor;
            if (limit == 3 && i == 2 && answer != 2)
                color = answer > 0   ? QColor("#16a34a")
                        : answer < 0 ? QColor("#dc2626")
                                     : QColor("#eab308");
            painter.setPen(QPen(color.darker(), 1));
            painter.setBrush(color);
            painter.drawEllipse(points[i], 6, 6);
            painter.setPen(QColor("#0f172a"));
            QString label = limit == 3   ? QString(i == 0   ? "A"
                                                   : i == 1 ? "B"
                                                            : "P")
                            : limit == 4 ? QString(QChar('A' + int(i)))
                                         : QString("P%1").arg(qulonglong(i + 1));
            painter.drawText(points[i] + QPointF(9, -9), label);
        }
    }
};
class TaskWindow : public QMainWindow {
  public:
    Canvas *canvas = new Canvas;
    QCheckBox *online = new QCheckBox("Онлайн-пересчёт");
    QCheckBox *circles = new QCheckBox("Описанные окружности");
    QTextBrowser *result = new QTextBrowser;
    geometry::Intersection intersection;
    TaskWindow() {
        QVBoxLayout *controls;
        setupWindow(*this, "Пересечение двух отрезков", canvas, controls);
        canvas->limit = 4;
        auto *hint = new QLabel("Левая кнопка: добавить точку.\nПотяните точку мышью для "
                                "перемещения.\n«Очистить» — начать заново.");
        hint->setWordWrap(true);
        controls->addWidget(hint);
        online->setChecked(true);
        controls->addWidget(online);
        delete circles;
        circles = nullptr;
        addButton(controls, "Рассчитать", [this]() { calculate(); });
        addButton(controls, "Очистить", [this]() {
            canvas->points.clear();
            invalidate();
            result->setPlainText("Холст очищен.");
        });
        controls->addWidget(result, 1);
        canvas->changed = [this]() {
            if (online->isChecked())
                calculate();
            else {
                invalidate();
                result->setPlainText("Данные изменены. Нажмите «Рассчитать».");
            }
        };
        canvas->overlay = [this](QPainter &p) { draw(p); };
        connect(online, &QCheckBox::toggled, this, [this](bool enabled) {
            if (enabled)
                calculate();
        });
        calculate();
    }
    void invalidate() {
        intersection = {};
        canvas->update();
    }
    void calculate() {
        intersection = {};
        if (canvas->points.size() < 4) {
            result->setPlainText("Четыре клика: A, B, C, D. Затем «Рассчитать».");
            return;
        }
        auto &v = canvas->points;
        intersection = geometry::intersectSegments(
            geometry_qt::toGeometryPoint(v[0]), geometry_qt::toGeometryPoint(v[1]),
            geometry_qt::toGeometryPoint(v[2]), geometry_qt::toGeometryPoint(v[3]));
        if (intersection.kind == geometry::IntersectionKind::None)
            result->setPlainText(
                "Пересечения нет.\nПараллельные и раздельные отрезки не пересекаются.");
        else {
            auto a = geometry_qt::toQPointF(intersection.first),
                 b = geometry_qt::toQPointF(intersection.second);
            QString text =
                QString("Пересечение: (%1; %2)").arg(a.x(), 0, 'f', 2).arg(a.y(), 0, 'f', 2);
            if (intersection.kind == geometry::IntersectionKind::Overlap)
                text += QString(" — (%1; %2)\nОбщий участок выделен красным.")
                            .arg(b.x(), 0, 'f', 2)
                            .arg(b.y(), 0, 'f', 2);
            else
                text += "\nТочка выделена красным. Касание концом тоже считается пересечением.";
            result->setPlainText(text + "\nКоординаты экранные: Y вниз.");
        }
        canvas->update();
    }
    void draw(QPainter &p) {
        if (canvas->points.size() >= 2) {
            p.setPen(QPen(QColor("#2563eb"), 3));
            p.drawLine(canvas->points[0], canvas->points[1]);
        }
        if (canvas->points.size() >= 4) {
            p.setPen(QPen(QColor("#ea580c"), 3));
            p.drawLine(canvas->points[2], canvas->points[3]);
        }
        if (intersection.kind != geometry::IntersectionKind::None) {
            auto a = geometry_qt::toQPointF(intersection.first),
                 b = geometry_qt::toQPointF(intersection.second);
            p.setPen(QPen(QColor("#dc2626"), 7));
            p.setBrush(QColor("#dc2626"));
            if (intersection.kind == geometry::IntersectionKind::Overlap)
                p.drawLine(a, b);
            p.drawEllipse(a, 7, 7);
            p.drawEllipse(b, 7, 7);
        }
    }
    void smokeTest() {
        for (auto p : {QPointF(100, 100), QPointF(400, 400), QPointF(100, 400), QPointF(400, 100)})
            simulateClick(canvas, p);
        ensure(intersection.kind == geometry::IntersectionKind::Point &&
                   intersection.first.x == 250,
               "intersection via clicks");
        online->setChecked(false);
        simulateDrag(canvas, {400, 100}, {450, 120});
        ensure(intersection.kind == geometry::IntersectionKind::None, "stale intersection hidden");
        calculate();
        canvas->points = {{100, 150}, {400, 150}, {250, 150}, {550, 150}};
        calculate();
        ensure(intersection.kind == geometry::IntersectionKind::Overlap, "overlap highlighted");
    }
};

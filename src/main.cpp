#include "animated-layout.hpp"
#include <QApplication>
#include <QKeyEvent>
#include <QLabel>
#include <QOpenGLWidget>

class CustomWidget : public QOpenGLWidget
{
public:
    CustomWidget() : QOpenGLWidget(nullptr)
    {
        animated_layout = new AnimatedLayout();

        QLabel* label_c = new QLabel("Press\nSpace Key!");
        label_c->setStyleSheet("background-color: rgba(64, 128, 128, 0.5);");
        label_c->setAlignment(Qt::AlignCenter);
        animated_layout->addWidget(label_c);

        QLabel* label_m = new QLabel("Press\nSpace Key!");
        label_m->setStyleSheet("background-color: rgba(128, 64, 128, 0.5);");
        label_m->setAlignment(Qt::AlignCenter);
        animated_layout->addWidget(label_m);

        QLabel* label_y = new QLabel("Press\nSpace Key!");
        label_y->setStyleSheet("background-color: rgba(128, 128, 64, 0.5);");
        label_y->setAlignment(Qt::AlignCenter);
        animated_layout->addWidget(label_y);

        this->setLayout(animated_layout);
    }

protected:
    void keyPressEvent(QKeyEvent* event) override
    {
        if (event->key() == Qt::Key_Space)
        {
            animated_layout->setRandomTargetPositions();
        }
    }
    void initializeGL() override
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  // 开启透明混合模式
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // 设置背景颜色
    }

    void paintGL() override
    {
        glClear(GL_COLOR_BUFFER_BIT); // 每帧都清空屏幕
        // 渲染自定义内容
    }

    void resizeGL(int w, int h) override
    {
        glViewport(0, 0, w, h);  // 设置OpenGL视口
    }
private:
    AnimatedLayout* animated_layout;
};

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    CustomWidget widget;
    widget.show();

    return app.exec();
}

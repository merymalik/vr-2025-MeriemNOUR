#ifndef VRWIDGET_H
#define VRWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QMatrix4x4>
#include <QMouseEvent>
#include <QTimer>

class VRWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit VRWidget(QWidget *parent = nullptr);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    void initializeBuffer();
    void initializeShader();

public slots:
    void startAnimation();
    void stopAnimation();
    void changeFov(int value);
    void changeOpacity(int newOpacity);
    // Amelioration
    void toggleWireframe();

private:
    QOpenGLShaderProgram m_program;
    QOpenGLBuffer m_vbo;
    QOpenGLVertexArrayObject m_vao;

    QMatrix4x4 m_model;
    QMatrix4x4 m_projView;

    float angleX;
    float angleY;

    QPointF oldPos;

    QTimer *timer;
    float fov = 45.0f;

private:
    bool wireframe = false;
    int opacity = 100;
};

#endif // VRWIDGET_H

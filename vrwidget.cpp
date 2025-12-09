#include "vrwidget.h"
#include <QVector3D>
#include <vector>

// ======================= CONSTRUCTEUR =======================

VRWidget::VRWidget(QWidget *parent)
    : QOpenGLWidget(parent), angleX(0.0f), angleY(0.0f)
{
    setMouseTracking(true);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [=](){
        angleY += 1.0f;
        update();
    });
}




// ======================= INITIALISATION OPENGL =======================

void VRWidget::initializeGL()
{
    initializeOpenGLFunctions();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.0f, 0.566f, 0.867f, 1.0f);

    initializeBuffer();
    initializeShader();

    m_projView.setToIdentity();
    float aspect = float(width()) / float(height() == 0 ? 1 : height());
    m_projView.perspective(fov, aspect, 0.1f, 100.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);



}

// ======================= RESIZE =======================

void VRWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);

    float aspect = float(w) / float(h == 0 ? 1 : h);
    m_projView.setToIdentity();
    m_projView.perspective(fov, aspect, 0.1f, 100.0f);

    update();
}


// ======================= SOURIS =======================

void VRWidget::mousePressEvent(QMouseEvent *event)
{
    oldPos = event->position();
}

void VRWidget::mouseMoveEvent(QMouseEvent *event)
{
    float dx = (event->position().x() - oldPos.x()) / width();
    float dy = (event->position().y() - oldPos.y()) / height();

    angleX += dy * 180.0f;
    angleY += dx * 180.0f;

    oldPos = event->position();
    QOpenGLWidget::update();
}

// ======================= AFFICHAGE =======================

void VRWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_model.setToIdentity();

    // T2 : éloignement
    m_model.translate(0.4f, 0.4f, -3.0f);

    // Inclinaison 3D de départ (vue en relief)
    m_model.rotate(30.0f, 1.0f, 0.0f, 0.0f);
    m_model.rotate(30.0f, 0.0f, 1.0f, 0.0f);

    // Rotation contrôlée essayons un par un par la souris
    m_model.rotate(angleX, 1.0f, 0.0f, 0.0f);
    m_model.rotate(angleY, 0.0f, 1.0f, 0.0f);

    // ❌ SUPPRIMER : cette translation décale le cube en bas de l'écran
    // m_model.translate(-0.5f, -0.5f, -0.5f);


    QMatrix4x4 mvp = m_projView * m_model;

    m_program.bind();
    m_program.setUniformValue("uModel", mvp);
    float alpha = opacity / 100.0f;   // conversion 0–1
    m_program.setUniformValue("u_Opacity", alpha);

    if (wireframe)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    m_vao.bind();
    for (int i = 0; i < 6; ++i)
        glDrawArrays(GL_TRIANGLE_FAN, i * 4, 4);
    m_vao.release();

    m_program.release();
}

// ======================= VBO =======================

void VRWidget::initializeBuffer()
{
    m_vbo = QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);

    QVector3D A(0, 0, 0);
    QVector3D B(1, 0, 0);
    QVector3D C(1, 1, 0);
    QVector3D D(0, 1, 0);

    QVector3D E(0, 0, 1);
    QVector3D F(1, 0, 1);
    QVector3D G(1, 1, 1);
    QVector3D H(0, 1, 1);

    QVector3D rouge(1, 0, 0);
    QVector3D vert(0, 1, 0);
    QVector3D bleu(0, 0, 1);
    QVector3D magenta(1, 0, 1);
    QVector3D jaune(1, 1, 0);
    QVector3D cyan(0, 1, 1);

    std::vector<QVector3D> vertexData = {

    A, B, C, D,
        E, F, G, H,
        A, B, F, E,
        D, C, G, H,
        B, C, G, F,
        A, D, H, E,

        rouge, rouge, rouge, rouge,
        vert, vert, vert, vert,
        bleu, bleu, bleu, bleu,
        magenta, magenta, magenta, magenta,
        jaune, jaune, jaune, jaune,
        cyan, cyan, cyan, cyan

};

m_vbo.create();
m_vbo.bind();
m_vbo.allocate(vertexData.data(),
               static_cast<int>(vertexData.size() * sizeof(QVector3D)));
m_vbo.release();
}

// ======================= SHADERS =======================

void VRWidget::initializeShader()
{
    m_program.addShaderFromSourceCode(QOpenGLShader::Vertex,
                                      "attribute vec3 rv_Position;"
                                      "attribute vec3 rv_Color;"
                                      "uniform mat4 uModel;"
                                      "uniform float u_Opacity;"
                                      "varying vec4 vColor;"
                                      "void main() {"
                                      "   gl_Position = uModel * vec4(rv_Position, 1.0);"
                                      "   vColor = vec4(rv_Color, u_Opacity);"
                                      "}"
                                      );

    m_program.addShaderFromSourceCode(QOpenGLShader::Fragment,
                                      "varying vec4 vColor;"
                                      "void main() {"
                                      "   gl_FragColor = vColor;"
                                      "}"
                                      );


    m_program.link();
    m_program.bind();

    m_vao.create();
    m_vao.bind();
    m_vbo.bind();

    int posLocation = m_program.attributeLocation("rv_Position");
    int colLocation = m_program.attributeLocation("rv_Color");

    m_program.enableAttributeArray(posLocation);
    m_program.enableAttributeArray(colLocation);
    int offsetCouleur = sizeof(QVector3D) * 24;

    m_program.setAttributeBuffer(posLocation, GL_FLOAT, 0, 3);
    m_program.setAttributeBuffer(colLocation, GL_FLOAT, offsetCouleur, 3);
    m_vbo.release();
    m_vao.release();
    m_program.release();
}

void VRWidget::startAnimation()
{
    if (timer)
        timer->start(30);
}

void VRWidget::stopAnimation()

{
    if (timer)
        timer->stop();
}
void VRWidget::changeFov(int value)
{
    fov = float(value);

    if (fov < 10.0f)  fov = 10.0f;
    if (fov > 120.0f) fov = 120.0f;

    float aspect = float(width()) / float(height() == 0 ? 1 : height());
    m_projView.setToIdentity();
    m_projView.perspective(fov, aspect, 0.1f, 100.0f);

    update();
}
void VRWidget::changeOpacity(int newOpacity)
{
    opacity = newOpacity;   // valeur entre 0 et 100
    update();               // force le rafraîchissement
}
void VRWidget::toggleWireframe()
{
    wireframe = !wireframe;
    update();
}

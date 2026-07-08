#include <QApplication>
#include <QPushButton>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QPushButton button("Merhaba Qt!");
    button.resize(200, 60);
    button.show();

    return app.exec();
}

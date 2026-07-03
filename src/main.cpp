#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QFont>

class GuessGame : public QMainWindow
{
public:
    GuessGame()
    {
        QWidget *central = new QWidget;
        setCentralWidget(central);

        auto *layout = new QVBoxLayout(central);

        QLabel *title = new QLabel("🎯 Sayı Tahmin Oyunu");
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        title->setFont(font);
        title->setAlignment(Qt::AlignCenter);

        info = new QLabel("1 ile 100 arasında bir sayı tuttum.");
        info->setAlignment(Qt::AlignCenter);

        input = new QLineEdit;
        input->setPlaceholderText("Tahmininizi girin");

        guessButton = new QPushButton("Tahmin Et");
        restartButton = new QPushButton("Yeni Oyun");

        attemptsLabel = new QLabel;

        auto *buttons = new QHBoxLayout;
        buttons->addWidget(guessButton);
        buttons->addWidget(restartButton);

        layout->addWidget(title);
        layout->addWidget(info);
        layout->addWidget(input);
        layout->addLayout(buttons);
        layout->addWidget(attemptsLabel);

        resize(420,220);
        setWindowTitle("Qt Sayı Tahmin Oyunu");

        newGame();

        connect(guessButton,&QPushButton::clicked,[this](){

            bool ok;

            int value=input->text().toInt(&ok);

            if(!ok)
            {
                QMessageBox::warning(this,"Hata","Lütfen geçerli bir sayı giriniz.");
                return;
            }

            attempts++;

            if(value==secret)
            {
                info->setText("🎉 Tebrikler! Doğru tahmin.");
                QMessageBox::information(
                    this,
                    "Kazandınız",
                    QString("Doğru sayı %1\nToplam deneme: %2")
                        .arg(secret)
                        .arg(attempts));
            }
            else if(value<secret)
            {
                info->setText("📈 Daha büyük bir sayı deneyin.");
            }
            else
            {
                info->setText("📉 Daha küçük bir sayı deneyin.");
            }

            attemptsLabel->setText(
                QString("Deneme Sayısı: %1").arg(attempts));

            input->clear();
        });

        connect(restartButton,&QPushButton::clicked,[this](){
            newGame();
        });

        connect(input,&QLineEdit::returnPressed,[this](){
            guessButton->click();
        });
    }

private:

    void newGame()
    {
        secret=QRandomGenerator::global()->bounded(1,101);
        attempts=0;

        info->setText("1 ile 100 arasında bir sayı tuttum.");
        attemptsLabel->setText("Deneme Sayısı: 0");
        input->clear();

        // Test amaçlı görmek istersen:
        // qDebug() << secret;
    }

    QLabel *info;
    QLabel *attemptsLabel;
    QLineEdit *input;
    QPushButton *guessButton;
    QPushButton *restartButton;

    int secret;
    int attempts;
};

int main(int argc,char *argv[])
{
    QApplication app(argc,argv);

    GuessGame game;
    game.show();

    return app.exec();
}
#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QGroupBox>
#include <QFormLayout>
#include <QInputDialog>
#include "logic/DataGenerator.h"
#include "io/CsvManager.h"
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUi();
    updateUniversitiesTable(); 
    updateApplicantsTable();
}

void MainWindow::setupUi() {
    setWindowTitle("Распределение абитуриентов");
    resize(1100, 700); 

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // left
    QVBoxLayout *leftLayout = new QVBoxLayout();
    m_exitButton = new QPushButton("Выход");
    m_exitButton->setStyleSheet("background-color: #F44336; color: white; font-weight: bold; padding: 2px;");
    m_exitButton->setMaximumWidth(100); 
    leftLayout->addWidget(m_exitButton);

    QHBoxLayout *fileAppLayout = new QHBoxLayout();
    m_importAppBtn = new QPushButton("Импорт");
    m_exportAppBtn = new QPushButton("Экспорт");
    fileAppLayout->addWidget(m_importAppBtn);
    fileAppLayout->addWidget(m_exportAppBtn);
    leftLayout->addLayout(fileAppLayout);

    QGroupBox *inputGroup = new QGroupBox("Добавить абитуриента");
    QFormLayout *formLayout = new QFormLayout(inputGroup);
    
    m_nameEdit = new QLineEdit();
    m_countryEdit = new QLineEdit();
    m_scoreEdit = new QLineEdit();
    m_preferencesEdit = new QLineEdit();
    m_olympiadCheck = new QCheckBox("Олимпиадник (БВИ)");
    
    formLayout->addRow("ФИО:", m_nameEdit);
    formLayout->addRow("Страна:", m_countryEdit);
    formLayout->addRow("Балл:", m_scoreEdit);
    formLayout->addRow("Предпочтения вузов:", m_preferencesEdit);  
    formLayout->addRow("", m_olympiadCheck);

    m_addButton = new QPushButton("Добавить в список");
    m_addButton->setStyleSheet("background-color: #4CAF50; color: white; font-weight: bold;");
    formLayout->addRow(m_addButton);

    leftLayout->addWidget(inputGroup);

    leftLayout->addWidget(new QLabel("Список абитуриентов:"));
    m_applicantsTable = new QTableWidget(0, 5);
    m_applicantsTable->setHorizontalHeaderLabels({"ФИО", "Страна", "Балл", "БВИ", "Предпочтения"});
    m_applicantsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_applicantsTable->setEditTriggers(QAbstractItemView::DoubleClicked);
    leftLayout->addWidget(m_applicantsTable);

    m_clearButton = new QPushButton("Очистить список");
    leftLayout->addWidget(m_clearButton);

    m_generateButton = new QPushButton("Сгенерировать абитуриентов");
    m_generateButton->setStyleSheet("background-color: #9C27B0; color: white; font-weight: bold;");
    leftLayout->addWidget(m_generateButton);

    // right
    QVBoxLayout *rightLayout = new QVBoxLayout();

    rightLayout->addSpacing(28);
    
    QHBoxLayout *fileUniLayout = new QHBoxLayout();
    m_importUniBtn = new QPushButton("Импорт вузов");
    m_exportUniBtn = new QPushButton("Экспорт вузов");
    fileUniLayout->addWidget(m_importUniBtn);
    fileUniLayout->addWidget(m_exportUniBtn);
    rightLayout->addLayout(fileUniLayout);

    QGroupBox *uniInputGroup = new QGroupBox("Добавить университет");
    QFormLayout *uniFormLayout = new QFormLayout(uniInputGroup);
    
    m_uniNameEdit = new QLineEdit();
    m_uniScoreEdit = new QLineEdit();
    m_uniSeatsEdit = new QLineEdit();

    m_uniPrioSpinBox = new QSpinBox();
    m_uniPrioSpinBox->setMinimum(1);
    m_uniPrioSpinBox->setMaximum(99);
    
    uniFormLayout->addRow("Название:", m_uniNameEdit);
    uniFormLayout->addRow("Проходной балл:", m_uniScoreEdit);
    uniFormLayout->addRow("Кол-во мест:", m_uniSeatsEdit);
    uniFormLayout->addRow("Приоритет (от 1):", m_uniPrioSpinBox); 
    
    m_addUniButton = new QPushButton("Добавить вуз"); 
    m_addUniButton->setStyleSheet("background-color: #FF9800; color: white; font-weight: bold;");
    uniFormLayout->addRow(m_addUniButton);

    rightLayout->addWidget(uniInputGroup);

    rightLayout->addWidget(new QLabel("Университеты (в порядке приоритета):"));
    m_universitiesTable = new QTableWidget(0, 4);
    m_universitiesTable->setHorizontalHeaderLabels({"Приоритет", "Вуз", "Проходной балл", "Занято / Мест"});
    m_universitiesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_universitiesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    rightLayout->addWidget(m_universitiesTable);

    // кнопки изменения приоритета
    QHBoxLayout *prioButtonsLayout = new QHBoxLayout();
    m_upButton = new QPushButton("Приоритет выше");
    m_downButton = new QPushButton("Приоритет ниже");
    prioButtonsLayout->addWidget(m_upButton);
    prioButtonsLayout->addWidget(m_downButton);
    rightLayout->addLayout(prioButtonsLayout);

    m_algorithmCombo = new QComboBox();
    m_algorithmCombo->addItem("Жадный алгоритм");
    m_algorithmCombo->addItem("Гейл-Шепли");
    rightLayout->addWidget(new QLabel("Алгоритм распределения:"));
    rightLayout->addWidget(m_algorithmCombo);

    m_distributeButton = new QPushButton("РАСПРЕДЕЛИТЬ СТУДЕНТОВ");
    m_distributeButton->setStyleSheet("background-color: #2196F3; color: white; font-weight: bold; padding: 10px; font-size: 14px;");
    rightLayout->addWidget(m_distributeButton);

    rightLayout->addWidget(new QLabel("Результаты распределения:"));
    m_resultsTable = new QTableWidget(0, 2);
    m_resultsTable->setHorizontalHeaderLabels({"Абитуриент", "Куда зачислен"});
    m_resultsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_resultsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    rightLayout->addWidget(m_resultsTable);

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 1);

    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::onAddApplicantClicked);
    connect(m_clearButton, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(m_distributeButton, &QPushButton::clicked, this, &MainWindow::onDistributeClicked);
    connect(m_addUniButton, &QPushButton::clicked, this, &MainWindow::onAddUniversityClicked);
    connect(m_upButton, &QPushButton::clicked, this, &MainWindow::onMoveUpClicked);
    connect(m_downButton, &QPushButton::clicked, this, &MainWindow::onMoveDownClicked);
    connect(m_applicantsTable, &QTableWidget::cellChanged, this, &MainWindow::onApplicantCellChanged); 
    connect(m_generateButton, &QPushButton::clicked, this, &MainWindow::onGenerateClicked);
    connect(m_exportAppBtn, &QPushButton::clicked, this, &MainWindow::onExportApplicantsClicked);
    connect(m_importAppBtn, &QPushButton::clicked, this, &MainWindow::onImportApplicantsClicked);
    connect(m_exportUniBtn, &QPushButton::clicked, this, &MainWindow::onExportUniversitiesClicked);
    connect(m_importUniBtn, &QPushButton::clicked, this, &MainWindow::onImportUniversitiesClicked);
    connect(m_exitButton, &QPushButton::clicked, this, &MainWindow::onExitClicked);

}

void MainWindow::onAddApplicantClicked() {
    QString name = m_nameEdit->text().trimmed();
    QString country = m_countryEdit->text().trimmed();
    QString scoreStr = m_scoreEdit->text().trimmed();
    QString preferencesStr = m_preferencesEdit->text().trimmed();

    if (name.isEmpty() || country.isEmpty() || scoreStr.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните все поля");
        return;
    }

    bool ok;
    int score = scoreStr.toInt(&ok);
    if (!ok || score < 0 || score > 300) {
        QMessageBox::warning(this, "Ошибка", "Балл должен быть числом от 0 до 300");
        return;
    }

    // Парсинг предпочтений
    QVector<QString> preferences;
    if (!preferencesStr.isEmpty()) {
        QStringList parts = preferencesStr.split(',', Qt::SkipEmptyParts);
        for (const QString& part : parts) {
            preferences.append(part.trimmed());
        }
    }

    Applicant app(name, country, score, false);
    app.setPreferences(preferences);
    m_manager.addApplicant(app);
    
    m_nameEdit->clear();
    m_countryEdit->clear();
    m_scoreEdit->clear();
    m_preferencesEdit->clear();

    updateApplicantsTable();
}

void MainWindow::updateApplicantsTable() {
    m_applicantsTable->blockSignals(true);
    
    const auto& apps = m_manager.getApplicants();
    m_applicantsTable->setRowCount(apps.size());

    for (int i = 0; i < apps.size(); ++i) {
        m_applicantsTable->setItem(i, 0, new QTableWidgetItem(apps[i].getName()));
        m_applicantsTable->setItem(i, 1, new QTableWidgetItem(apps[i].getCountry()));
        m_applicantsTable->setItem(i, 2, new QTableWidgetItem(QString::number(apps[i].getScore())));
        m_applicantsTable->setItem(i, 3, new QTableWidgetItem(apps[i].isOlympiadWinner() ? "Да" : "Нет"));
        
        QString prefs;
        if (apps[i].getPreferences().isEmpty()) {
            prefs = "По общему распределению";
        } else {
            prefs = apps[i].getPreferences().join(", ");
        }
        m_applicantsTable->setItem(i, 4, new QTableWidgetItem(prefs));
    }
    
    m_applicantsTable->blockSignals(false);
}

void MainWindow::updateUniversitiesTable() {
    const auto& unis = m_manager.getUniversities();
    m_universitiesTable->setRowCount(unis.size());

    for (int i = 0; i < unis.size(); ++i) {
        m_universitiesTable->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        m_universitiesTable->setItem(i, 1, new QTableWidgetItem(unis[i].getName()));
        m_universitiesTable->setItem(i, 2, new QTableWidgetItem(QString::number(unis[i].getPassingScore())));
        QString seatsInfo = QString::number(unis[i].getEnrolled()) + " / " + QString::number(unis[i].getSeats());
        m_universitiesTable->setItem(i, 3, new QTableWidgetItem(seatsInfo));
    }
}

void MainWindow::onClearClicked() {
    m_manager.clearApplicants();
    updateApplicantsTable();
    m_resultsTable->setRowCount(0);
}

void MainWindow::onDistributeClicked() {
    if (m_manager.getApplicants().isEmpty()) {
        QMessageBox::information(this, "Пусто", "Добавьте хотя бы одного абитуриента.");
        return;
    }

    QVector<QPair<QString, QString>> results;
    
    if (m_algorithmCombo->currentIndex() == 0) {
        results = m_manager.runDistribution(); // Жадный
    } else {
        results = m_manager.runGaleShapley(); // Гейл-Шепли
    }

    m_resultsTable->setRowCount(0); // Очистка перед новым распределением
    m_resultsTable->setRowCount(results.size());
    for (int i = 0; i < results.size(); ++i) {
        m_resultsTable->setItem(i, 0, new QTableWidgetItem(results[i].first));
        
        QTableWidgetItem *resultItem = new QTableWidgetItem(results[i].second);

        if (results[i].second == "Не зачислен") {
            resultItem->setForeground(QBrush(Qt::red));
        } else {
            resultItem->setForeground(QBrush(Qt::darkGreen));
        }
        m_resultsTable->setItem(i, 1, resultItem);
    }
}

void MainWindow::onAddUniversityClicked() {
    QString name = m_uniNameEdit->text().trimmed();
    QString scoreStr = m_uniScoreEdit->text().trimmed();
    QString seatsStr = m_uniSeatsEdit->text().trimmed();
    int priority = m_uniPrioSpinBox->value();

    if (name.isEmpty() || scoreStr.isEmpty() || seatsStr.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Необходимо заполнить все поля");
        return;
    }

    if (m_manager.hasUniversity(name)) {
        QMessageBox::warning(this, "Ошибка", "Университет с таким названием уже существует");
        return;
    }

    bool okScore, okSeats;
    int score = scoreStr.toInt(&okScore);
    int seats = seatsStr.toInt(&okSeats);

    if (!okScore || score < 0 || score > 300) {
        QMessageBox::warning(this, "Ошибка", "Проходной балл должен быть числом от 0 до 300");
        return;
    }
    
    if (!okSeats || seats <= 0) {
        QMessageBox::warning(this, "Ошибка", "Количество мест должно быть больше нуля");
        return;
    }

    m_manager.insertUniversity(priority - 1, University(name, score, seats));
    
    m_uniNameEdit->clear();
    m_uniScoreEdit->clear();
    m_uniSeatsEdit->clear();
    
    m_uniPrioSpinBox->setValue(m_manager.getUniversities().size() + 1); 
    
    updateUniversitiesTable();
}

void MainWindow::onMoveUpClicked() {
    int currentRow = m_universitiesTable->currentRow();
    if (currentRow <= 0) {
        QMessageBox::information(this, "Внимание", "Выбран вуз с самым высоким приоритетом");
        return;
    }
    
    m_manager.moveUniversityUp(currentRow);
    updateUniversitiesTable();
    
    m_universitiesTable->selectRow(currentRow - 1); 
}

void MainWindow::onMoveDownClicked() {
    int currentRow = m_universitiesTable->currentRow();
    if (currentRow < 0 || currentRow >= m_manager.getUniversities().size() - 1) {
        QMessageBox::information(this, "Внимание", "Выбран вуз с самым низким приоритетом");
        return;
    }
    
    m_manager.moveUniversityDown(currentRow);
    updateUniversitiesTable();
    
    m_universitiesTable->selectRow(currentRow + 1);
}

void MainWindow::onApplicantCellChanged(int row, int column) {
    if (column == 3) return;
    
    auto& apps = m_manager.getApplicantsMutable();
    if (row < 0 || row >= apps.size()) return;
    
    QTableWidgetItem* item = m_applicantsTable->item(row, column);
    if (!item) return;
    
    QString value = item->text().trimmed();
    
    if (column == 0) {
        apps[row].setName(value);
    } else if (column == 1) {
        apps[row].setCountry(value);
    } else if (column == 2) {
        bool ok;
        int score = value.toInt(&ok);
        if (!ok || score < 0 || score > 300) {
            QMessageBox::warning(this, "Ошибка", "Балл должен быть числом от 0 до 300");
            item->setText(QString::number(apps[row].getScore()));
            return;
        }
        apps[row].setScore(score);
    }
}

void MainWindow::onGenerateClicked() {
    bool ok;
    int count = QInputDialog::getInt(this, "Генерация данных", 
                                     "Сколько абитуриентов сгенерировать?", 
                                     50, 1, 10000, 1, &ok);
    if (!ok) return;

    auto generatedApps = DataGenerator::generate(count);
    m_manager.addApplicants(generatedApps);

    updateApplicantsTable();
}

void MainWindow::onExportApplicantsClicked() {
    QString filePath = QFileDialog::getSaveFileName(this, "Экспорт абитуриентов", 
                                                    "applicants.csv", "CSV Files (*.csv)");
    if (filePath.isEmpty()) return;

    if (CsvManager::exportApplicants(m_manager.getApplicants(), filePath)) {
        QMessageBox::information(this, "Успех", "Абитуриенты успешно экспортированы!");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл.");
    }
}

void MainWindow::onImportApplicantsClicked() {
    QString filePath = QFileDialog::getOpenFileName(this, "Импорт абитуриентов", 
                                                    "", "CSV Files (*.csv)");
    if (filePath.isEmpty()) return;

    QString errorMsg;
    auto importedApps = CsvManager::importApplicants(filePath, errorMsg);
    
    if (!errorMsg.isEmpty()) {
        QMessageBox::critical(this, "Ошибка импорта", errorMsg);
        return;
    }

    m_manager.addApplicants(importedApps);
    updateApplicantsTable();
    QMessageBox::information(this, "Успех", QString("Импортировано %1 абитуриентов.").arg(importedApps.size()));
}

void MainWindow::onExportUniversitiesClicked() {
    QString filePath = QFileDialog::getSaveFileName(this, "Экспорт университетов", 
                                                    "universities.csv", "CSV Files (*.csv)");
    if (filePath.isEmpty()) return;

    if (CsvManager::exportUniversities(m_manager.getUniversities(), filePath)) {
        QMessageBox::information(this, "Успех", "Университеты успешно экспортированы!");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл.");
    }
}

void MainWindow::onImportUniversitiesClicked() {
    QString filePath = QFileDialog::getOpenFileName(this, "Импорт университетов", 
                                                    "", "CSV Files (*.csv)");
    if (filePath.isEmpty()) return;

    QString errorMsg;
    auto importedUnis = CsvManager::importUniversities(filePath, errorMsg);
    
    if (!errorMsg.isEmpty()) {
        QMessageBox::critical(this, "Ошибка импорта", errorMsg);
        return;
    }

    m_manager.clearUniversities();
    
    // Используем существующий метод, добавляя в конец списка
    for (const auto& uni : importedUnis) {
        m_manager.insertUniversity(m_manager.getUniversities().size(), uni);
    }
    
    updateUniversitiesTable();
    QMessageBox::information(this, "Успех", QString("Импортировано %1 вузов.").arg(importedUnis.size()));
}

void MainWindow::onExitClicked() {
    this->close();
}
#pragma once

#include <QMainWindow>
#include <QLineEdit>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include "logic/DistributionManager.h"
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>

class MainWindow : public QMainWindow {
    Q_OBJECT 

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

private slots:
    void onAddApplicantClicked();
    void onClearClicked();
    void onDistributeClicked();
    void onAddUniversityClicked();
    void onMoveUpClicked();
    void onMoveDownClicked();
    void onGenerateClicked(); 
    void onApplicantCellChanged(int row, int column);
    
    void onExportApplicantsClicked();
    void onImportApplicantsClicked();
    void onExportUniversitiesClicked();
    void onImportUniversitiesClicked();

    void onExitClicked();


private:
    void setupUi();
    void updateApplicantsTable();
    void updateUniversitiesTable();

    DistributionManager m_manager;

    QLineEdit *m_nameEdit;
    QLineEdit *m_countryEdit;
    QLineEdit *m_scoreEdit;
    QLineEdit *m_preferencesEdit;
    QCheckBox *m_olympiadCheck;
    QComboBox *m_algorithmCombo;

    QPushButton *m_exitButton;
    
    QPushButton *m_addButton;
    QPushButton *m_clearButton;
    QPushButton *m_distributeButton;
    QPushButton *m_generateButton;
    
    QPushButton *m_exportAppBtn;
    QPushButton *m_importAppBtn;
    QPushButton *m_exportUniBtn;
    QPushButton *m_importUniBtn;

    QTableWidget *m_applicantsTable;
    QTableWidget *m_universitiesTable;
    QTableWidget *m_resultsTable;

    QLineEdit *m_uniNameEdit;
    QLineEdit *m_uniScoreEdit;
    QLineEdit *m_uniSeatsEdit;
    QPushButton *m_addUniButton;

    QPushButton *m_upButton;
    QPushButton *m_downButton;

    QSpinBox *m_uniPrioSpinBox;
};
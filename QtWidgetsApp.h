#pragma once

#include <QtWidgets/QWidget>
#include <QtWidgets/QTreeWidget>
#include <QMessageBox>
#include <QFile>
#include <QXmlStreamReader>
#include <QtXml/QDomDocument>

#include "ui_QtWidgetsApp.h"

class QtWidgetsApp : public QWidget
{
    Q_OBJECT

public:
    QtWidgetsApp(QWidget* parent = nullptr);
    ~QtWidgetsApp();

private slots:
    void LoadXMLData();
    void ParseCompany(QXmlStreamReader &xml);
    void ParseDepartment(QXmlStreamReader& xml, QTreeWidgetItem* parent);
	void ParseEmployee(QXmlStreamReader& xml, QTreeWidgetItem* parent);

    void OnCancelButton();
    void OnHideButton();

private:
    Ui::QtWidgetsAppClass ui;

    void SetupTreeWidget();
    void LoadXmlWithDom();
};


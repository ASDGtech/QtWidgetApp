#include "QtWidgetsApp.h"

//using namespace Ui;

QtWidgetsApp::QtWidgetsApp(QWidget *parent) : QWidget(parent)
{
	ui.setupUi(this);

	SetupTreeWidget();
//	LoadXMLData();
	LoadXmlWithDom();

	_thread = new WorkerThread(this);
	connect(_thread, &WorkerThread::Updated, this, &QtWidgetsApp::Update);
	connect(_thread, &WorkerThread::Finished, this, &QtWidgetsApp::OnFinished);

	ui.xmlTree->setContextMenuPolicy(Qt::CustomContextMenu);
	connect(ui.xmlTree, &QTreeWidget::customContextMenuRequested, this, &QtWidgetsApp::ShowContextMenu);
	connect(ui.btnHide, &QPushButton::clicked, this, &QtWidgetsApp::OnHideButton);
	connect(ui.btnCancel, &QPushButton::clicked, this, &QtWidgetsApp::OnCancelButton);
}

QtWidgetsApp::~QtWidgetsApp()
{
	if (_thread->isRunning())
	{
		_thread->stop();
		_thread->wait();
	}
}

void QtWidgetsApp::OnCancelButton()
{
	_thread->stop();
	_thread->wait();
//	this->close();
}

void QtWidgetsApp::OnHideButton()
{
	ui.barProgress->setValue(0);
	_thread->start();
}

void QtWidgetsApp::Update(int value)
{
	ui.barProgress->setValue(value);
}

void QtWidgetsApp::OnFinished()
{

}

void QtWidgetsApp::ShowContextMenu(const QPoint& pos)
{
	QTreeWidgetItem* item = ui.xmlTree->itemAt(pos);
	if (!item) return;

	QMenu menu(this);
	if (item->parent())
	{
		menu.addAction("Employees info", [item]()
			{
				QString info = QString("Employee: %1\nPosition: %2\nID: %3")
					.arg(item->text(0))
					.arg(item->text(1))
					.arg(item->text(2));
				QMessageBox::information(nullptr, "Information", info);
			});
	}
	else
	{
		menu.addAction("Information about department", [item]()	{ QMessageBox::information(nullptr, "Department", item->text(0)); });
	}
	menu.exec(ui.xmlTree->mapToGlobal(pos));
}

void QtWidgetsApp::SetupTreeWidget()
{
	ui.xmlTree->setHeaderLabels(QStringList() << "Name" << "Office" << "ID");
	ui.xmlTree->setColumnWidth(0, 250);
	ui.xmlTree->setSortingEnabled(true);
	ui.xmlTree->setAlternatingRowColors(true);
}

void QtWidgetsApp::LoadXMLData()
{
	QFile file("C:\\Shared\\data.xml");
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		QMessageBox::warning(this, "Warning", "Open file failed!");
		return;
	}

	QXmlStreamReader xml(&file);

	ui.xmlTree->clear();
	while (!xml.atEnd() && !xml.hasError())
	{
		QXmlStreamReader::TokenType token = xml.readNext();
		if(token == QXmlStreamReader::StartDocument)
			continue;

		if (token == QXmlStreamReader::StartElement)
		{
			if (xml.name() == "Company")
				ParseCompany(xml);
		}

		if (xml.hasError())
			QMessageBox::warning(this, "Error!", xml.errorString());

		file.close();
		ui.xmlTree->expandAll();
	}
}

void QtWidgetsApp::LoadXmlWithDom()
{
	QFile file("C:\\Shared\\data.xml");
	if (!file.open(QIODevice::ReadOnly))
	{
		QMessageBox::warning(this, "Warning", "Can't open file!");
		return;
	}

	QDomDocument doc;
	if (!doc.setContent(&file))
	{
		QMessageBox::warning(this, "Warning", "Document parsing error!");
		file.close();
		return;
	}
	file.close();

	ui.xmlTree->clear();
	QDomElement root = doc.documentElement();
	QDomNodeList departments = root.elementsByTagName("Department");
	for (int i = 0; i < departments.count(); i++)
	{
		QDomElement dept = departments.at(i).toElement();
		QString deptName = dept.attribute("name");

		QTreeWidgetItem* deptItem = new QTreeWidgetItem();
		deptItem->setText(0, deptName);
		deptItem->setIcon(0, QIcon(":/QtWidgetsApp/icons/department.png"));
		ui.xmlTree->addTopLevelItem(deptItem);

		QDomNodeList employees = dept.elementsByTagName("Employee");
		for (int j = 0; j < employees.count(); j++)
		{
			QDomElement emp = employees.at(j).toElement();
			QString id = emp.attribute("id");
			QString position = emp.attribute("position");
			QString name = emp.text();

			QTreeWidgetItem* empItem = new QTreeWidgetItem();
			empItem->setText(0, name);
			empItem->setText(1, position);
			empItem->setText(2, id);
			empItem->setIcon(0, QIcon(":/QtWidgetsApp/icons/employee.ico"));
			deptItem->addChild(empItem);
		}
	}
	ui.xmlTree->expandAll();
}

void QtWidgetsApp::ParseCompany(QXmlStreamReader& xml)
{
	while (!(xml.tokenType() == QXmlStreamReader::EndElement && xml.name() == "Company"))
	{ 
		if (xml.tokenType() == QXmlStreamReader::StartElement)
		{
			if (xml.name() == "Department")
			{
				ParseDepartment(xml, nullptr);
			}
		}
		xml.readNext();
	}
}

void QtWidgetsApp::ParseDepartment(QXmlStreamReader& xml, QTreeWidgetItem* parent)
{
	QString deptName = xml.attributes().value("name").toString();

	QTreeWidgetItem* deptItem = new QTreeWidgetItem();
	deptItem->setText(0, deptName);
	deptItem->setIcon(0, QIcon(":/QtWidgetsApp/icons/department.png"));

	if (parent)
	{
		parent->addChild(deptItem);
	}
	else
	{
		ui.xmlTree->addTopLevelItem(deptItem);
	}

	xml.readNext();
	while (!(xml.tokenType() == QXmlStreamReader::EndElement && xml.name() == "Department"))
	{
		if (xml.tokenType() == QXmlStreamReader::StartElement)
		{
			if (xml.name() == "Employee")
			{
				ParseEmployee(xml, deptItem);
			}
		}
		xml.readNext();
	}
}

void QtWidgetsApp::ParseEmployee(QXmlStreamReader& xml, QTreeWidgetItem* parent)
{
	QString id = xml.attributes().value("id").toString();
	QString position = xml.attributes().value("position").toString();
	QString name = xml.readElementText();

	QTreeWidgetItem* employeeItem = new QTreeWidgetItem();
	employeeItem->setText(0, name);
	employeeItem->setText(1, position);
	employeeItem->setText(2, id);
	employeeItem->setIcon(0, QIcon(":/QtWidgetsApp/icons/employee.ico"));

	employeeItem->setData(0, Qt::UserRole, id);
	parent->addChild(employeeItem);
}
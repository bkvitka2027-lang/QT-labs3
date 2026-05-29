#include "mainwindow.h"
#include <QMenuBar>
#include <QToolBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableView>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QFormLayout>

TicketModel::TicketModel(QObject *parent) : QAbstractTableModel(parent)
{
    Ticket t1;
    t1.id = 1;
    t1.title = "Printer Error";
    t1.description = "Cannot print documents";
    t1.status = "Open";
    t1.priority = "High";
    m_tickets.append(t1);

    Ticket t2;
    t2.id = 2;
    t2.title = "Network Issue";
    t2.description = "VPN connection failed";
    t2.status = "In Progress";
    t2.priority = "Medium";
    m_tickets.append(t2);

    Ticket t3;
    t3.id = 3;
    t3.title = "Email Problem";
    t3.description = "Outlook not sending";
    t3.status = "Resolved";
    t3.priority = "Low";
    m_tickets.append(t3);
}

int TicketModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_tickets.size();
}

int TicketModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : 5;
}

QVariant TicketModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || role != Qt::DisplayRole) return QVariant();
    if (index.row() < 0 || index.row() >= m_tickets.size()) return QVariant();
    const Ticket &t = m_tickets[index.row()];
    switch(index.column()) {
    case 0: return t.id;
    case 1: return t.title;
    case 2: return t.priority;
    case 3: return t.status;
    case 4: return t.description.left(30);
    default: return QVariant();
    }
}

QVariant TicketModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole) return QVariant();
    switch(section) {
    case 0: return "ID";
    case 1: return "Title";
    case 2: return "Priority";
    case 3: return "Status";
    case 4: return "Description";
    default: return QVariant();
    }
}

void TicketModel::addTicket(const Ticket &t)
{
    beginInsertRows(QModelIndex(), m_tickets.size(), m_tickets.size());
    m_tickets.append(t);
    endInsertRows();
}

void TicketModel::updateTicket(int row, const Ticket &t)
{
    if (row < 0 || row >= m_tickets.size()) return;
    m_tickets[row] = t;
    emit dataChanged(index(row, 0), index(row, 4));
}

void TicketModel::removeTicket(int row)
{
    if (row < 0 || row >= m_tickets.size()) return;
    beginRemoveRows(QModelIndex(), row, row);
    m_tickets.removeAt(row);
    endRemoveRows();
}

Ticket TicketModel::getTicket(int row) const
{
    if (row < 0 || row >= m_tickets.size()) return Ticket();
    return m_tickets[row];
}

int TicketModel::getNextId() const
{
    int max = 0;
    for (const Ticket &t : m_tickets)
        if (t.id > max) max = t.id;
    return max + 1;
}

TicketFilter::TicketFilter(QObject *parent) : QSortFilterProxyModel(parent) {}

void TicketFilter::setFilter(const QString &text)
{
    m_filter = text;
    invalidateFilter();
}

void TicketFilter::setStatusFilter(const QString &status)
{
    m_statusFilter = status;
    invalidateFilter();
}

void TicketFilter::setPriorityFilter(const QString &priority)
{
    m_priorityFilter = priority;
    invalidateFilter();
}

bool TicketFilter::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    QModelIndex titleIdx = sourceModel()->index(sourceRow, 1, sourceParent);
    QModelIndex statusIdx = sourceModel()->index(sourceRow, 3, sourceParent);
    QModelIndex priorityIdx = sourceModel()->index(sourceRow, 2, sourceParent);

    QString title = sourceModel()->data(titleIdx).toString();
    QString status = sourceModel()->data(statusIdx).toString();
    QString priority = sourceModel()->data(priorityIdx).toString();

    if (!m_filter.isEmpty() && !title.contains(m_filter, Qt::CaseInsensitive))
        return false;
    if (!m_statusFilter.isEmpty() && status != m_statusFilter)
        return false;
    if (!m_priorityFilter.isEmpty() && priority != m_priorityFilter)
        return false;
    return true;
}

TicketDialog::TicketDialog(QWidget *parent) : QDialog(parent), m_mode(Create)
{
    setMinimumSize(400, 400);
    QVBoxLayout *main = new QVBoxLayout(this);
    QFormLayout *form = new QFormLayout();

    idLabel = new QLabel();
    titleEdit = new QLineEdit();
    descEdit = new QTextEdit();
    statusCombo = new QComboBox();
    priorityCombo = new QComboBox();

    statusCombo->addItems({"Open", "In Progress", "Resolved", "Closed"});
    priorityCombo->addItems({"Low", "Medium", "High", "Critical"});

    form->addRow("ID:", idLabel);
    form->addRow("Title:", titleEdit);
    form->addRow("Description:", descEdit);
    form->addRow("Status:", statusCombo);
    form->addRow("Priority:", priorityCombo);
    main->addLayout(form);

    QHBoxLayout *btns = new QHBoxLayout();
    saveBtn = new QPushButton("Save");
    editBtn = new QPushButton("Edit");
    cancelBtn = new QPushButton("Cancel");
    closeBtn = new QPushButton("Close");
    btns->addWidget(saveBtn);
    btns->addWidget(editBtn);
    btns->addWidget(cancelBtn);
    btns->addWidget(closeBtn);
    main->addLayout(btns);

    connect(saveBtn, &QPushButton::clicked, this, &TicketDialog::onSave);
    connect(editBtn, &QPushButton::clicked, this, &TicketDialog::onEdit);
    connect(cancelBtn, &QPushButton::clicked, this, &TicketDialog::onCancel);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::reject);
}

void TicketDialog::setMode(Mode mode)
{
    m_mode = mode;
    updateUI();
}

void TicketDialog::setTicket(const Ticket &t)
{
    m_ticket = t;
    idLabel->setText(QString::number(t.id));
    titleEdit->setText(t.title);
    descEdit->setPlainText(t.description);
    statusCombo->setCurrentText(t.status);
    priorityCombo->setCurrentText(t.priority);
    updateUI();
}

Ticket TicketDialog::getTicket() const
{
    Ticket t = m_ticket;
    t.title = titleEdit->text().trimmed();
    t.description = descEdit->toPlainText().trimmed();
    t.status = statusCombo->currentText();
    t.priority = priorityCombo->currentText();
    return t;
}

void TicketDialog::updateUI()
{
    bool edit = (m_mode == Edit || m_mode == Create);
    bool isCreate = (m_mode == Create);
    bool isView = (m_mode == View);

    titleEdit->setReadOnly(!edit);
    descEdit->setReadOnly(!edit);
    statusCombo->setEnabled(edit);
    priorityCombo->setEnabled(edit);

    saveBtn->setVisible(edit);
    cancelBtn->setVisible(edit);
    editBtn->setVisible(isView);
    closeBtn->setVisible(isView);

    if (isCreate) setWindowTitle("Create Ticket");
    else if (isView) setWindowTitle("View Ticket");
    else setWindowTitle("Edit Ticket");

    saveBtn->setEnabled(!titleEdit->text().trimmed().isEmpty());
}

void TicketDialog::onSave()
{
    if (!titleEdit->text().trimmed().isEmpty())
        accept();
}

void TicketDialog::onEdit()
{
    m_mode = Edit;
    updateUI();
}

void TicketDialog::onCancel()
{
    if (m_mode == Create)
        reject();
    else {
        m_mode = View;
        updateUI();
    }
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setupUI();
    setupMenu();
    updateButtons();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI()
{
    setWindowTitle("Helpdesk");
    resize(900, 500);

    QWidget *central = new QWidget(this);
    QVBoxLayout *main = new QVBoxLayout(central);

    QHBoxLayout *filterBar = new QHBoxLayout();
    filterBar->addWidget(new QLabel("Search:"));
    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("Search by title...");
    filterBar->addWidget(m_searchEdit);

    filterBar->addWidget(new QLabel("Status:"));
    m_statusCombo = new QComboBox();
    m_statusCombo->addItems({"All", "Open", "In Progress", "Resolved", "Closed"});
    filterBar->addWidget(m_statusCombo);

    filterBar->addWidget(new QLabel("Priority:"));
    m_priorityCombo = new QComboBox();
    m_priorityCombo->addItems({"All", "Low", "Medium", "High", "Critical"});
    filterBar->addWidget(m_priorityCombo);
    filterBar->addStretch();
    main->addLayout(filterBar);

    m_model = new TicketModel(this);
    m_filter = new TicketFilter(this);
    m_filter->setSourceModel(m_model);

    m_table = new QTableView();
    m_table->setModel(m_filter);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setSortingEnabled(true);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    main->addWidget(m_table);

    setCentralWidget(central);

    connect(m_searchEdit, &QLineEdit::textChanged, this, &MainWindow::onFilter);
    connect(m_statusCombo, &QComboBox::currentTextChanged, this, &MainWindow::onStatusFilter);
    connect(m_priorityCombo, &QComboBox::currentTextChanged, this, &MainWindow::onPriorityFilter);
    connect(m_table->selectionModel(), &QItemSelectionModel::selectionChanged, this, &MainWindow::updateButtons);
    connect(m_table, &QTableView::doubleClicked, this, [this](const QModelIndex&) { onView(); });
}

void MainWindow::setupMenu()
{
    QMenuBar *bar = menuBar();
    QMenu *fileMenu = bar->addMenu("File");
    QAction *exit = new QAction("Exit", this);
    exit->setShortcut(QKeySequence::Quit);
    connect(exit, &QAction::triggered, this, &QWidget::close);
    fileMenu->addAction(exit);

    QMenu *ticketMenu = bar->addMenu("Ticket");
    m_newAction = new QAction("New", this);
    m_newAction->setShortcut(QKeySequence::New);
    connect(m_newAction, &QAction::triggered, this, &MainWindow::onNew);
    ticketMenu->addAction(m_newAction);
    ticketMenu->addSeparator();

    m_viewAction = new QAction("View", this);
    m_viewAction->setShortcut(Qt::Key_F2);
    connect(m_viewAction, &QAction::triggered, this, &MainWindow::onView);
    ticketMenu->addAction(m_viewAction);

    m_editAction = new QAction("Edit", this);
    m_editAction->setShortcut(Qt::Key_F3);
    connect(m_editAction, &QAction::triggered, this, &MainWindow::onEdit);
    ticketMenu->addAction(m_editAction);

    m_deleteAction = new QAction("Delete", this);
    m_deleteAction->setShortcut(Qt::Key_Delete);
    connect(m_deleteAction, &QAction::triggered, this, &MainWindow::onDelete);
    ticketMenu->addAction(m_deleteAction);

    QToolBar *bar2 = addToolBar("Main");
    bar2->addAction(m_newAction);
    bar2->addSeparator();
    bar2->addAction(m_viewAction);
    bar2->addAction(m_editAction);
    bar2->addAction(m_deleteAction);
}

int MainWindow::currentRow() const
{
    QModelIndex idx = m_table->currentIndex();
    if (!idx.isValid()) return -1;
    return m_filter->mapToSource(idx).row();
}

void MainWindow::updateButtons()
{
    bool has = (currentRow() >= 0);
    m_viewAction->setEnabled(has);
    m_editAction->setEnabled(has);
    m_deleteAction->setEnabled(has);
}

void MainWindow::onNew()
{
    TicketDialog dlg(this);
    dlg.setMode(TicketDialog::Create);
    if (dlg.exec() == QDialog::Accepted) {
        Ticket t = dlg.getTicket();
        t.id = m_model->getNextId();
        m_model->addTicket(t);
        updateButtons();
    }
}

void MainWindow::onView()
{
    int row = currentRow();
    if (row < 0) return;
    TicketDialog dlg(this);
    dlg.setMode(TicketDialog::View);
    dlg.setTicket(m_model->getTicket(row));
    dlg.exec();
}

void MainWindow::onEdit()
{
    int row = currentRow();
    if (row < 0) return;
    TicketDialog dlg(this);
    dlg.setMode(TicketDialog::Edit);
    dlg.setTicket(m_model->getTicket(row));
    if (dlg.exec() == QDialog::Accepted) {
        m_model->updateTicket(row, dlg.getTicket());
        updateButtons();
    }
}

void MainWindow::onDelete()
{
    int row = currentRow();
    if (row < 0) return;
    if (QMessageBox::question(this, "Confirm", "Delete this ticket?") == QMessageBox::Yes) {
        m_model->removeTicket(row);
        updateButtons();
    }
}

void MainWindow::onFilter(const QString &text)
{
    m_filter->setFilter(text);
    updateButtons();
}

void MainWindow::onStatusFilter(const QString &status)
{
    m_filter->setStatusFilter(status == "All" ? "" : status);
    updateButtons();
}

void MainWindow::onPriorityFilter(const QString &priority)
{
    m_filter->setPriorityFilter(priority == "All" ? "" : priority);
    updateButtons();
}

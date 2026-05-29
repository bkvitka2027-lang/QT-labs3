#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QAbstractTableModel>
#include <QSortFilterProxyModel>
#include <QDialog>

struct Ticket
{
    int id;
    QString title;
    QString description;
    QString status;
    QString priority;
};

class TicketModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    TicketModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    void addTicket(const Ticket &t);
    void updateTicket(int row, const Ticket &t);
    void removeTicket(int row);
    Ticket getTicket(int row) const;
    int getNextId() const;
private:
    QList<Ticket> m_tickets;
};

class TicketFilter : public QSortFilterProxyModel
{
    Q_OBJECT
public:
    TicketFilter(QObject *parent = nullptr);
    void setFilter(const QString &text);
    void setStatusFilter(const QString &status);
    void setPriorityFilter(const QString &priority);
protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;
private:
    QString m_filter;
    QString m_statusFilter;
    QString m_priorityFilter;
};

class TicketDialog : public QDialog
{
    Q_OBJECT
public:
    enum Mode { View, Edit, Create };
    TicketDialog(QWidget *parent = nullptr);
    void setMode(Mode mode);
    void setTicket(const Ticket &t);
    Ticket getTicket() const;
private slots:
    void onSave();
    void onEdit();
    void onCancel();
private:
    void updateUI();
    Mode m_mode;
    Ticket m_ticket;
    class QLineEdit *titleEdit;
    class QTextEdit *descEdit;
    class QComboBox *statusCombo;
    class QComboBox *priorityCombo;
    class QLabel *idLabel;
    class QPushButton *saveBtn;
    class QPushButton *editBtn;
    class QPushButton *cancelBtn;
    class QPushButton *closeBtn;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void onNew();
    void onView();
    void onEdit();
    void onDelete();
    void onFilter(const QString &text);
    void onStatusFilter(const QString &status);
    void onPriorityFilter(const QString &priority);
private:
    void setupUI();
    void setupMenu();
    void updateButtons();
    int currentRow() const;

    TicketModel *m_model;
    TicketFilter *m_filter;
    class QTableView *m_table;
    class QLineEdit *m_searchEdit;
    class QComboBox *m_statusCombo;
    class QComboBox *m_priorityCombo;
    class QAction *m_newAction;
    class QAction *m_viewAction;
    class QAction *m_editAction;
    class QAction *m_deleteAction;
};

#endif

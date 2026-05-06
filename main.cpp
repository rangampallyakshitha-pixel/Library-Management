#include <QApplication>
#include <QMainWindow>
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QComboBox>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QDate>
#include <QList>

struct Book {
    int id;
    QString title;
    QString author;
    int total;
    int available;
};

struct Member {
    int id;
    QString name;
    QString phone;
};

struct IssueRecord {
    int id;
    int bookId;
    int memberId;
    QString issueDate;
    QString status;
};

class LibraryWindow : public QMainWindow {
private:
    QList<Book> books;
    QList<Member> members;
    QList<IssueRecord> issues;

    int bookIdCounter = 1;
    int memberIdCounter = 1;
    int issueIdCounter = 1;

    QTableWidget *bookTable, *memberTable, *issueTable, *searchTable;
    QLineEdit *bookTitle, *bookAuthor, *memberName, *memberPhone, *searchBox;
    QSpinBox *bookQty;
    QComboBox *bookCombo, *memberCombo;

public:
    LibraryWindow() {
        setWindowTitle("Library Management System");
        resize(950, 600);

        QTabWidget *tabs = new QTabWidget;
        tabs->addTab(createBookTab(), "Books");
        tabs->addTab(createMemberTab(), "Members");
        tabs->addTab(createIssueTab(), "Issue / Return");
        tabs->addTab(createSearchTab(), "Search");

        setCentralWidget(tabs);
    }

    QWidget* createBookTab() {
        QWidget *tab = new QWidget;
        QVBoxLayout *mainLayout = new QVBoxLayout;

        QHBoxLayout *form = new QHBoxLayout;

        bookTitle = new QLineEdit;
        bookAuthor = new QLineEdit;
        bookQty = new QSpinBox;
        bookQty->setMinimum(1);
        bookQty->setMaximum(1000);

        QPushButton *addBtn = new QPushButton("Add Book");

        form->addWidget(new QLabel("Title:"));
        form->addWidget(bookTitle);
        form->addWidget(new QLabel("Author:"));
        form->addWidget(bookAuthor);
        form->addWidget(new QLabel("Quantity:"));
        form->addWidget(bookQty);
        form->addWidget(addBtn);

        bookTable = new QTableWidget;
        bookTable->setColumnCount(5);
        bookTable->setHorizontalHeaderLabels({"ID", "Title", "Author", "Total", "Available"});
        bookTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

        mainLayout->addLayout(form);
        mainLayout->addWidget(bookTable);
        tab->setLayout(mainLayout);

        connect(addBtn, &QPushButton::clicked, this, [=]() {
            addBook();
        });

        return tab;
    }

    QWidget* createMemberTab() {
        QWidget *tab = new QWidget;
        QVBoxLayout *mainLayout = new QVBoxLayout;

        QHBoxLayout *form = new QHBoxLayout;

        memberName = new QLineEdit;
        memberPhone = new QLineEdit;
        QPushButton *addBtn = new QPushButton("Add Member");

        form->addWidget(new QLabel("Name:"));
        form->addWidget(memberName);
        form->addWidget(new QLabel("Phone:"));
        form->addWidget(memberPhone);
        form->addWidget(addBtn);

        memberTable = new QTableWidget;
        memberTable->setColumnCount(3);
        memberTable->setHorizontalHeaderLabels({"ID", "Name", "Phone"});
        memberTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

        mainLayout->addLayout(form);
        mainLayout->addWidget(memberTable);
        tab->setLayout(mainLayout);

        connect(addBtn, &QPushButton::clicked, this, [=]() {
            addMember();
        });

        return tab;
    }

    QWidget* createIssueTab() {
        QWidget *tab = new QWidget;
        QVBoxLayout *mainLayout = new QVBoxLayout;

        QHBoxLayout *form = new QHBoxLayout;

        bookCombo = new QComboBox;
        memberCombo = new QComboBox;

        QPushButton *issueBtn = new QPushButton("Issue Book");
        QPushButton *returnBtn = new QPushButton("Return Selected Book");

        form->addWidget(new QLabel("Book:"));
        form->addWidget(bookCombo);
        form->addWidget(new QLabel("Member:"));
        form->addWidget(memberCombo);
        form->addWidget(issueBtn);

        issueTable = new QTableWidget;
        issueTable->setColumnCount(5);
        issueTable->setHorizontalHeaderLabels({"Issue ID", "Book", "Member", "Issue Date", "Status"});
        issueTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

        mainLayout->addLayout(form);
        mainLayout->addWidget(issueTable);
        mainLayout->addWidget(returnBtn);

        tab->setLayout(mainLayout);

        connect(issueBtn, &QPushButton::clicked, this, [=]() {
            issueBook();
        });

        connect(returnBtn, &QPushButton::clicked, this, [=]() {
            returnBook();
        });

        return tab;
    }

    QWidget* createSearchTab() {
        QWidget *tab = new QWidget;
        QVBoxLayout *mainLayout = new QVBoxLayout;
        QHBoxLayout *form = new QHBoxLayout;

        searchBox = new QLineEdit;
        QPushButton *searchBtn = new QPushButton("Search");
        QPushButton *showAllBtn = new QPushButton("Show All");

        form->addWidget(new QLabel("Title / Author:"));
        form->addWidget(searchBox);
        form->addWidget(searchBtn);
        form->addWidget(showAllBtn);

        searchTable = new QTableWidget;
        searchTable->setColumnCount(5);
        searchTable->setHorizontalHeaderLabels({"ID", "Title", "Author", "Total", "Available"});
        searchTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

        mainLayout->addLayout(form);
        mainLayout->addWidget(searchTable);

        tab->setLayout(mainLayout);

        connect(searchBtn, &QPushButton::clicked, this, [=]() {
            searchBooks();
        });

        connect(showAllBtn, &QPushButton::clicked, this, [=]() {
            showAllBooksInSearch();
        });

        return tab;
    }

    void addBook() {
        QString title = bookTitle->text().trimmed();
        QString author = bookAuthor->text().trimmed();
        int quantity = bookQty->value();

        if (title.isEmpty() || author.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please enter book title and author.");
            return;
        }

        Book b;
        b.id = bookIdCounter++;
        b.title = title;
        b.author = author;
        b.total = quantity;
        b.available = quantity;

        books.append(b);

        bookTitle->clear();
        bookAuthor->clear();
        bookQty->setValue(1);

        refreshBookTable();
        refreshCombos();

        QMessageBox::information(this, "Success", "Book added successfully.");
    }

    void addMember() {
        QString name = memberName->text().trimmed();
        QString phone = memberPhone->text().trimmed();

        if (name.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please enter member name.");
            return;
        }

        Member m;
        m.id = memberIdCounter++;
        m.name = name;
        m.phone = phone;

        members.append(m);

        memberName->clear();
        memberPhone->clear();

        refreshMemberTable();
        refreshCombos();

        QMessageBox::information(this, "Success", "Member added successfully.");
    }

    void issueBook() {
        if (bookCombo->currentIndex() == -1 || memberCombo->currentIndex() == -1) {
            QMessageBox::warning(this, "Error", "Please select book and member.");
            return;
        }

        int bookId = bookCombo->currentData().toInt();
        int memberId = memberCombo->currentData().toInt();

        for (Book &b : books) {
            if (b.id == bookId) {
                if (b.available <= 0) {
                    QMessageBox::warning(this, "Error", "Book is not available.");
                    return;
                }

                b.available--;

                IssueRecord r;
                r.id = issueIdCounter++;
                r.bookId = bookId;
                r.memberId = memberId;
                r.issueDate = QDate::currentDate().toString("dd-MM-yyyy");
                r.status = "Issued";

                issues.append(r);

                refreshBookTable();
                refreshIssueTable();
                refreshCombos();

                QMessageBox::information(this, "Success", "Book issued successfully.");
                return;
            }
        }
    }

    void returnBook() {
        int row = issueTable->currentRow();

        if (row < 0) {
            QMessageBox::warning(this, "Error", "Please select an issued book.");
            return;
        }

        int issueId = issueTable->item(row, 0)->text().toInt();

        for (IssueRecord &r : issues) {
            if (r.id == issueId && r.status == "Issued") {
                r.status = "Returned";

                for (Book &b : books) {
                    if (b.id == r.bookId) {
                        b.available++;
                        break;
                    }
                }

                refreshBookTable();
                refreshIssueTable();
                refreshCombos();

                QMessageBox::information(this, "Success", "Book returned successfully.");
                return;
            }
        }
    }

    QString getBookTitle(int id) {
        for (const Book &b : books) {
            if (b.id == id)
                return b.title;
        }
        return "Unknown";
    }

    QString getMemberName(int id) {
        for (const Member &m : members) {
            if (m.id == id)
                return m.name;
        }
        return "Unknown";
    }

    void refreshBookTable() {
        bookTable->setRowCount(books.size());

        for (int i = 0; i < books.size(); i++) {
            bookTable->setItem(i, 0, new QTableWidgetItem(QString::number(books[i].id)));
            bookTable->setItem(i, 1, new QTableWidgetItem(books[i].title));
            bookTable->setItem(i, 2, new QTableWidgetItem(books[i].author));
            bookTable->setItem(i, 3, new QTableWidgetItem(QString::number(books[i].total)));
            bookTable->setItem(i, 4, new QTableWidgetItem(QString::number(books[i].available)));
        }
    }

    void refreshMemberTable() {
        memberTable->setRowCount(members.size());

        for (int i = 0; i < members.size(); i++) {
            memberTable->setItem(i, 0, new QTableWidgetItem(QString::number(members[i].id)));
            memberTable->setItem(i, 1, new QTableWidgetItem(members[i].name));
            memberTable->setItem(i, 2, new QTableWidgetItem(members[i].phone));
        }
    }

    void refreshIssueTable() {
        issueTable->setRowCount(0);

        for (const IssueRecord &r : issues) {
            if (r.status == "Issued") {
                int row = issueTable->rowCount();
                issueTable->insertRow(row);

                issueTable->setItem(row, 0, new QTableWidgetItem(QString::number(r.id)));
                issueTable->setItem(row, 1, new QTableWidgetItem(getBookTitle(r.bookId)));
                issueTable->setItem(row, 2, new QTableWidgetItem(getMemberName(r.memberId)));
                issueTable->setItem(row, 3, new QTableWidgetItem(r.issueDate));
                issueTable->setItem(row, 4, new QTableWidgetItem(r.status));
            }
        }
    }

    void refreshCombos() {
        bookCombo->clear();
        memberCombo->clear();

        for (const Book &b : books) {
            if (b.available > 0) {
                bookCombo->addItem(
                    QString::number(b.id) + " - " + b.title + " (" + QString::number(b.available) + " available)",
                    b.id
                );
            }
        }

        for (const Member &m : members) {
            memberCombo->addItem(QString::number(m.id) + " - " + m.name, m.id);
        }
    }

    void searchBooks() {
        QString key = searchBox->text().trimmed().toLower();

        searchTable->setRowCount(0);

        for (const Book &b : books) {
            if (b.title.toLower().contains(key) || b.author.toLower().contains(key)) {
                int row = searchTable->rowCount();
                searchTable->insertRow(row);

                searchTable->setItem(row, 0, new QTableWidgetItem(QString::number(b.id)));
                searchTable->setItem(row, 1, new QTableWidgetItem(b.title));
                searchTable->setItem(row, 2, new QTableWidgetItem(b.author));
                searchTable->setItem(row, 3, new QTableWidgetItem(QString::number(b.total)));
                searchTable->setItem(row, 4, new QTableWidgetItem(QString::number(b.available)));
            }
        }
    }

    void showAllBooksInSearch() {
        searchTable->setRowCount(books.size());

        for (int i = 0; i < books.size(); i++) {
            searchTable->setItem(i, 0, new QTableWidgetItem(QString::number(books[i].id)));
            searchTable->setItem(i, 1, new QTableWidgetItem(books[i].title));
            searchTable->setItem(i, 2, new QTableWidgetItem(books[i].author));
            searchTable->setItem(i, 3, new QTableWidgetItem(QString::number(books[i].total)));
            searchTable->setItem(i, 4, new QTableWidgetItem(QString::number(books[i].available)));
        }
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    LibraryWindow window;
    window.show();

    return app.exec();
}

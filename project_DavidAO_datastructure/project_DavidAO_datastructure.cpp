#include "project_DavidAO_datastructure.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QScrollArea>
#include <sstream>
#include <iomanip>

project_DavidAO_datastructure::project_DavidAO_datastructure(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    
    setWindowTitle("Sistema de Transporte - La Mancha | AVL + Grafos");
    setMinimumSize(1200, 800);
    
    setupUIStyles();
    
    graphVisualizer = new GraphVisualizer(this);
    graphVisualizer->setMinimumSize(1200, 800);
    
    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidget(graphVisualizer);
    scrollArea->setWidgetResizable(false);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setStyleSheet("QScrollArea { border: none; background-color: #2b2b2b; }");
    
    ui.graphVisualizerLayout->addWidget(scrollArea);
    
    setupConnections();
    loadData();
    refreshUserTable();
    refreshStationTable();
    
    ui.statusBar->showMessage("Sistema listo. Usuarios cargados: " + 
        QString::number(userTree.getInOrder().size()) + 
        " | Estaciones: " + QString::number(transportGraph.getStationCount()));
}

project_DavidAO_datastructure::~project_DavidAO_datastructure()
{
    saveData();
}

void project_DavidAO_datastructure::setupUIStyles() {
    QString buttonStyle = 
        "QPushButton {"
        "   background-color: #4CAF50;"
        "   color: white;"
        "   border: none;"
        "   padding: 8px 16px;"
        "   font-size: 11pt;"
        "   font-weight: bold;"
        "   border-radius: 4px;"
        "   min-width: 120px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #45a049;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #3d8b40;"
        "}";

    QString algorithmButtonStyle = 
        "QPushButton {"
        "   background-color: #2196F3;"
        "   color: white;"
        "   border: none;"
        "   padding: 8px 16px;"
        "   font-size: 11pt;"
        "   font-weight: bold;"
        "   border-radius: 4px;"
        "   min-width: 140px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #0b7dda;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #0a6bc5;"
        "}";

    QString deleteButtonStyle = 
        "QPushButton {"
        "   background-color: #f44336;"
        "   color: white;"
        "   border: none;"
        "   padding: 8px 16px;"
        "   font-size: 11pt;"
        "   font-weight: bold;"
        "   border-radius: 4px;"
        "   min-width: 120px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #da190b;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #c5170a;"
        "}";

    QString traversalButtonStyle = 
        "QPushButton {"
        "   background-color: #FF9800;"
        "   color: white;"
        "   border: none;"
        "   padding: 8px 16px;"
        "   font-size: 11pt;"
        "   font-weight: bold;"
        "   border-radius: 4px;"
        "   min-width: 120px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #e68900;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #cc7a00;"
        "}";

    QString fileButtonStyle = 
        "QPushButton {"
        "   background-color: #9C27B0;"
        "   color: white;"
        "   border: none;"
        "   padding: 8px 16px;"
        "   font-size: 11pt;"
        "   font-weight: bold;"
        "   border-radius: 4px;"
        "   min-width: 140px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #8a1c9e;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #77188a;"
        "}";

    ui.btnAddUser->setStyleSheet(buttonStyle);
    ui.btnSearchUser->setStyleSheet(buttonStyle);
    ui.btnDeleteUser->setStyleSheet(deleteButtonStyle);
    
    ui.btnInOrder->setStyleSheet(traversalButtonStyle);
    ui.btnPreOrder->setStyleSheet(traversalButtonStyle);
    ui.btnPostOrder->setStyleSheet(traversalButtonStyle);
    ui.btnSortByName->setStyleSheet(buttonStyle);
    
    ui.btnAddStation->setStyleSheet(buttonStyle);
    ui.btnAddRoute->setStyleSheet(buttonStyle);
    
    ui.btnShortestPath->setStyleSheet(algorithmButtonStyle);
    ui.btnFloydWarshall->setStyleSheet(algorithmButtonStyle);
    ui.btnBFS->setStyleSheet(algorithmButtonStyle);
    ui.btnDFS->setStyleSheet(algorithmButtonStyle);
    ui.btnKruskal->setStyleSheet(algorithmButtonStyle);
    ui.btnPrim->setStyleSheet(algorithmButtonStyle);
    
    ui.btnLoadFiles->setStyleSheet(fileButtonStyle);
    ui.btnSaveFiles->setStyleSheet(fileButtonStyle);
    ui.btnGenerateReport->setStyleSheet(fileButtonStyle);
    
    QString groupBoxStyle = 
        "QGroupBox {"
        "   font-size: 12pt;"
        "   font-weight: bold;"
        "   border: 2px solid #888888;"
        "   border-radius: 6px;"
        "   margin-top: 12px;"
        "   padding: 15px;"
        "   background-color: rgba(50, 50, 50, 100);"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   subcontrol-position: top left;"
        "   padding: 5px 10px;"
        "   color: white;"
        "   background-color: #2196F3;"
        "   border-radius: 4px;"
        "}";
        
    ui.groupBoxUserActions->setStyleSheet(groupBoxStyle);
    ui.groupBoxTraversals->setStyleSheet(groupBoxStyle);
    ui.groupBoxStationActions->setStyleSheet(groupBoxStyle);
    ui.groupBoxShortestPath->setStyleSheet(groupBoxStyle);
    ui.groupBoxTraversal->setStyleSheet(groupBoxStyle);
    ui.groupBoxMST->setStyleSheet(groupBoxStyle);
    ui.groupBoxVisualization->setStyleSheet(groupBoxStyle);
    ui.groupBoxFileActions->setStyleSheet(groupBoxStyle);
    
    QString tableStyle = 
        "QTableWidget {"
        "   gridline-color: #555555;"
        "   font-size: 10pt;"
        "   selection-background-color: #4CAF50;"
        "   background-color: #2b2b2b;"
        "   color: white;"
        "}"
        "QHeaderView::section {"
        "   background-color: #2196F3;"
        "   color: white;"
        "   padding: 8px;"
        "   font-size: 11pt;"
        "   font-weight: bold;"
        "   border: 1px solid #1976D2;"
        "}";

    ui.tableUsers->setStyleSheet(tableStyle);
    ui.tableStations->setStyleSheet(tableStyle);
    
    ui.tableUsers->setAlternatingRowColors(true);
    ui.tableStations->setAlternatingRowColors(true);
    
    QString tabStyle = 
        "QTabWidget::pane {"
        "   border: 2px solid #555555;"
        "   border-radius: 4px;"
        "   background-color: #2b2b2b;"
        "}"
        "QTabBar::tab {"
        "   background-color: #3a3a4a;"
        "   color: #cccccc;"
        "   padding: 10px 20px;"
        "   font-size: 11pt;"
        "   font-weight: bold;"
        "   border: 1px solid #555555;"
        "   border-bottom: none;"
        "   border-top-left-radius: 4px;"
        "   border-top-right-radius: 4px;"
        "}"
        "QTabBar::tab:selected {"
        "   background-color: #2196F3;"
        "   color: white;"
        "}"
        "QTabBar::tab:hover {"
        "   background-color: #4a4a4a;"
        "   color: white;"
        "}";

    ui.tabWidget->setStyleSheet(tabStyle);
    
    ui.labelFileInfo->setStyleSheet("QLabel { color: #cccccc; background-color: #2b2b2b; padding: 10px; }");
}

void project_DavidAO_datastructure::setupConnections() {
    connect(ui.btnAddUser, &QPushButton::clicked, this, &project_DavidAO_datastructure::addUser);
    connect(ui.btnSearchUser, &QPushButton::clicked, this, &project_DavidAO_datastructure::searchUser);
    connect(ui.btnDeleteUser, &QPushButton::clicked, this, &project_DavidAO_datastructure::deleteUser);
    connect(ui.btnInOrder, &QPushButton::clicked, this, &project_DavidAO_datastructure::showUsersInOrder);
    connect(ui.btnPreOrder, &QPushButton::clicked, this, &project_DavidAO_datastructure::showUsersPreOrder);
    connect(ui.btnPostOrder, &QPushButton::clicked, this, &project_DavidAO_datastructure::showUsersPostOrder);
    connect(ui.btnSortByName, &QPushButton::clicked, this, &project_DavidAO_datastructure::showUsersSortedByName);
    
    connect(ui.btnAddStation, &QPushButton::clicked, this, &project_DavidAO_datastructure::addStation);
    connect(ui.btnAddRoute, &QPushButton::clicked, this, &project_DavidAO_datastructure::addRoute);
    connect(ui.btnShortestPath, &QPushButton::clicked, this, &project_DavidAO_datastructure::findShortestPath);
    connect(ui.btnFloydWarshall, &QPushButton::clicked, this, &project_DavidAO_datastructure::calculateFloydWarshall);
    connect(ui.btnBFS, &QPushButton::clicked, this, &project_DavidAO_datastructure::performBFS);
    connect(ui.btnDFS, &QPushButton::clicked, this, &project_DavidAO_datastructure::performDFS);
    connect(ui.btnKruskal, &QPushButton::clicked, this, &project_DavidAO_datastructure::calculateKruskal);
    connect(ui.btnPrim, &QPushButton::clicked, this, &project_DavidAO_datastructure::calculatePrim);
    
    connect(ui.btnLoadFiles, &QPushButton::clicked, this, &project_DavidAO_datastructure::loadFilesManually);
    connect(ui.btnSaveFiles, &QPushButton::clicked, this, &project_DavidAO_datastructure::saveFilesManually);
    connect(ui.btnGenerateReport, &QPushButton::clicked, this, &project_DavidAO_datastructure::generateReport);
}

void project_DavidAO_datastructure::loadData() {
    fileManager.loadUsers(userTree);
    fileManager.loadRoutes(transportGraph);
    graphVisualizer->setGraph(&transportGraph);
}

void project_DavidAO_datastructure::saveData() {
    fileManager.saveUsers(userTree);
    fileManager.saveRoutes(transportGraph);
}

void project_DavidAO_datastructure::refreshUserTable() {
    ui.tableUsers->setRowCount(0);
    ui.tableUsers->setColumnCount(4);
    ui.tableUsers->setHorizontalHeaderLabels({"Cedula", "Nombre", "Edad", "Saldo"});
    
    std::vector<User> users = userTree.getInOrder();
    for (const User& user : users) {
        int row = ui.tableUsers->rowCount();
        ui.tableUsers->insertRow(row);
        ui.tableUsers->setItem(row, 0, new QTableWidgetItem(QString::number(user.getIdentification())));
        ui.tableUsers->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(user.getName())));
        ui.tableUsers->setItem(row, 2, new QTableWidgetItem(QString::number(user.getAge())));
        ui.tableUsers->setItem(row, 3, new QTableWidgetItem(QString::number(user.getCardBalance(), 'f', 2)));
    }
}

void project_DavidAO_datastructure::refreshStationTable() {
    ui.tableStations->setRowCount(0);
    ui.tableStations->setColumnCount(4);
    ui.tableStations->setHorizontalHeaderLabels({"ID", "Nombre", "Latitud", "Longitud"});
    
    std::vector<Station> stations = transportGraph.getStations();
    for (const Station& station : stations) {
        int row = ui.tableStations->rowCount();
        ui.tableStations->insertRow(row);
        ui.tableStations->setItem(row, 0, new QTableWidgetItem(QString::number(station.getId())));
        ui.tableStations->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(station.getName())));
        ui.tableStations->setItem(row, 2, new QTableWidgetItem(QString::number(station.getLatitude(), 'f', 6)));
        ui.tableStations->setItem(row, 3, new QTableWidgetItem(QString::number(station.getLongitude(), 'f', 6)));
    }
}

void project_DavidAO_datastructure::updateGraphVisualization() {
    graphVisualizer->update();
}

void project_DavidAO_datastructure::showTreeVisualization(const QString& title, const std::vector<int>& highlightOrder) {
    QDialog* dialog = new QDialog(this);
    dialog->setWindowTitle(title);
    dialog->resize(1000, 700);
    dialog->setStyleSheet("QDialog { background-color: #f5f5f5; }");
    
    QVBoxLayout* layout = new QVBoxLayout(dialog);
    
    QLabel* titleLabel = new QLabel(dialog);
    titleLabel->setStyleSheet(
        "QLabel { "
        "   font-size: 14pt; "
        "   font-weight: bold; "
        "   color: #2196F3; "
        "   padding: 10px; "
        "   background-color: white; "
        "   border-radius: 6px; "
        "   border: 2px solid #2196F3; "
        "}"
    );
    titleLabel->setText(title);
    titleLabel->setAlignment(Qt::AlignCenter);
    
    QLabel* infoLabel = new QLabel(dialog);
    infoLabel->setStyleSheet(
        "QLabel { "
        "   font-size: 11pt; "
        "   padding: 12px; "
        "   background-color: white; "
        "   border-radius: 6px; "
        "   border: 1px solid #cccccc; "
        "   color: #333333; "
        "}"
    );
    infoLabel->setWordWrap(true);
    
    QLabel* legendLabel = new QLabel(dialog);
    legendLabel->setStyleSheet(
        "QLabel { "
        "   font-size: 10pt; "
        "   padding: 8px; "
        "   background-color: #fff9e6; "
        "   border-radius: 4px; "
        "   border: 1px solid #ffeb3b; "
        "   color: #000000; "
        "}"
    );
    legendLabel->setTextFormat(Qt::RichText);
    legendLabel->setText(
        "<b style='color: #000000;'>Leyenda:</b> "
        "<span style='color: #00aa00; font-weight: bold; font-size: 16pt;'>&bull;</span> <span style='color: #000000;'>Nodo normal</span> | "
        "<span style='color: #ff8c00; font-weight: bold; font-size: 16pt;'>&bull;</span> <span style='color: #000000;'>Nodo resaltado</span> | "
        "<b style='color: #000000;'>h=X</b> Altura del nodo en AVL"
    );
    
    QScrollArea* scrollArea = new QScrollArea(dialog);
    scrollArea->setStyleSheet("QScrollArea { border: 2px solid #cccccc; background-color: white; }");
    
    TreeVisualizer* treeViz = new TreeVisualizer(dialog);
    treeViz->setTree(&userTree, userTree.getRoot());
    treeViz->setMinimumSize(900, 500);
    
    scrollArea->setWidget(treeViz);
    scrollArea->setWidgetResizable(false);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    
    layout->addWidget(titleLabel);
    layout->addWidget(infoLabel);
    layout->addWidget(legendLabel);
    layout->addWidget(scrollArea);
    
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* closeButton = new QPushButton("Cerrar", dialog);
    closeButton->setStyleSheet(
        "QPushButton { "
        "   background-color: #f44336; "
        "   color: white; "
        "   padding: 10px 30px; "
        "   font-size: 12pt; "
        "   font-weight: bold; "
        "   border-radius: 5px; "
        "   border: none; "
        "}"
        "QPushButton:hover { "
        "   background-color: #da190b; "
        "}"
        "QPushButton:pressed { "
        "   background-color: #c5170a; "
        "}"
    );
    connect(closeButton, &QPushButton::clicked, dialog, &QDialog::accept);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(closeButton);
    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);
    
    if (!highlightOrder.empty()) {
        QString orderText = "<div style='background-color: white; padding: 5px;'>";
        orderText += "<b style='color: #000000; font-size: 12pt;'>Orden de recorrido:</b><br><br>";
        orderText += "<span style='font-size: 11pt; color: #000000;'>";
        
        for (size_t i = 0; i < highlightOrder.size(); i++) {
            User* user = userTree.search(highlightOrder[i]);
            if (user) {
                orderText += QString("<span style='font-weight:bold; color:#2196F3;'>%1</span> <span style='color:#666666;'>(%2)</span>")
                    .arg(highlightOrder[i])
                    .arg(QString::fromStdString(user->getName()));
            } else {
                orderText += QString("<span style='font-weight:bold; color:#2196F3;'>%1</span>").arg(highlightOrder[i]);
            }
            if (i < highlightOrder.size() - 1) {
                orderText += " <span style='color: #f44336; font-weight: bold;'>--&gt;</span> ";
            }
        }
        orderText += "</span></div>";
        infoLabel->setText(orderText);
        
        QTimer* timer = new QTimer(dialog);
        int currentIndex = 0;
        
        connect(timer, &QTimer::timeout, [=, &currentIndex]() mutable {
            if (currentIndex < highlightOrder.size()) {
                std::vector<int> highlighted(highlightOrder.begin(), highlightOrder.begin() + currentIndex + 1);
                treeViz->setHighlightedNodes(highlighted);
                currentIndex++;
            } else {
                timer->stop();
            }
        });
        
        timer->start(800);
    } else {
        infoLabel->setText(
            "<div style='background-color: white; padding: 5px;'>"
            "<b style='color: #000000; font-size: 12pt;'>Arbol AVL Auto-Balanceado</b><br>"
            "<span style='color: #666666; font-size: 10pt;'>Total de usuarios: " + 
            QString::number(userTree.getInOrder().size()) +
            "</span></div>"
        );
    }
    
    dialog->exec();
    delete dialog;
}

void project_DavidAO_datastructure::addUser() {
    bool ok;
    int id = QInputDialog::getInt(this, "Agregar Usuario", "Cedula (9 digitos)", 0, 100000000, 999999999, 1, &ok);
    if (!ok) return;
    
    if (id < 100000000 || id > 999999999) {
        QMessageBox::warning(this, "Error", "La cedula debe tener exactamente 9 digitos");
        return;
    }
    
    if (userTree.search(id)) {
        QMessageBox::warning(this, "Error", "Ya existe un usuario con esa cedula");
        return;
    }
    
    QString name = QInputDialog::getText(this, "Agregar Usuario", "Nombre completo", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;
    
    if (name.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Error", "El nombre no puede estar vacio");
        return;
    }
    
    int age = QInputDialog::getInt(this, "Agregar Usuario", "Edad", 18, 1, 120, 1, &ok);
    if (!ok) return;
    
    if (age < 1 || age > 120) {
        QMessageBox::warning(this, "Error", "La edad debe estar entre 1 y 120 anos");
        return;
    }
    
    double balance = QInputDialog::getDouble(this, "Agregar Usuario", "Saldo inicial", 0, 0, 999999, 2, &ok);
    if (!ok) return;
    
    if (balance < 0) {
        QMessageBox::warning(this, "Error", "El saldo no puede ser negativo");
        return;
    }
    
    User user(id, name.toStdString(), age, balance);
    userTree.insert(user);
    refreshUserTable();
    
    QMessageBox::information(this, "Exito", QString("Usuario con cedula %1 agregado correctamente").arg(id));
}

void project_DavidAO_datastructure::searchUser() {
    bool ok;
    int id = QInputDialog::getInt(this, "Buscar Usuario", "Cedula (9 digitos)", 0, 100000000, 999999999, 1, &ok);
    if (!ok) return;
    
    if (id < 100000000 || id > 999999999) {
        QMessageBox::warning(this, "Error", "La cedula debe tener exactamente 9 digitos");
        return;
    }
    
    User* user = userTree.search(id);
    if (user) {
        QString info = QString("Cedula: %1\nNombre: %2\nEdad: %3\nSaldo: %4")
            .arg(user->getIdentification())
            .arg(QString::fromStdString(user->getName()))
            .arg(user->getAge())
            .arg(user->getCardBalance(), 0, 'f', 2);
        QMessageBox::information(this, "Usuario Encontrado", info);
    } else {
        QMessageBox::warning(this, "No Encontrado", "No existe un usuario con esa cedula");
    }
}

void project_DavidAO_datastructure::deleteUser() {
    bool ok;
    int id = QInputDialog::getInt(this, "Eliminar Usuario", "Cedula (9 digitos)", 0, 100000000, 999999999, 1, &ok);
    if (!ok) return;
    
    if (id < 100000000 || id > 999999999) {
        QMessageBox::warning(this, "Error", "La cedula debe tener exactamente 9 digitos");
        return;
    }
    
    User* user = userTree.search(id);
    if (!user) {
        QMessageBox::warning(this, "Error", "No existe un usuario con esa cedula");
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirmar", 
        QString("Esta seguro de eliminar al usuario %1?").arg(QString::fromStdString(user->getName())),
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        if (userTree.remove(id)) {
            refreshUserTable();
            QMessageBox::information(this, "Exito", "Usuario eliminado correctamente");
        } else {
            QMessageBox::warning(this, "Error", "No se pudo eliminar el usuario");
        }
    }
}

void project_DavidAO_datastructure::showUsersInOrder() {
    if (userTree.isEmpty()) {
        QMessageBox::information(this, "In-Order", "No hay usuarios en el arbol");
        return;
    }
    
    std::vector<User> users = userTree.getInOrder();
    std::vector<int> order;
    for (const User& user : users) {
        order.push_back(user.getIdentification());
    }
    
    showTreeVisualization("Recorrido In-Order (Izquierda-Raiz-Derecha)", order);
}

void project_DavidAO_datastructure::showUsersPreOrder() {
    if (userTree.isEmpty()) {
        QMessageBox::information(this, "Pre-Order", "No hay usuarios en el arbol");
        return;
    }
    
    std::vector<User> users = userTree.getPreOrder();
    std::vector<int> order;
    for (const User& user : users) {
        order.push_back(user.getIdentification());
    }
    
    showTreeVisualization("Recorrido Pre-Order (Raiz-Izquierda-Derecha)", order);
}

void project_DavidAO_datastructure::showUsersPostOrder() {
    if (userTree.isEmpty()) {
        QMessageBox::information(this, "Post-Order", "No hay usuarios en el arbol");
        return;
    }
    
    std::vector<User> users = userTree.getPostOrder();
    std::vector<int> order;
    for (const User& user : users) {
        order.push_back(user.getIdentification());
    }
    
    showTreeVisualization("Recorrido Post-Order (Izquierda-Derecha-Raiz)", order);
}

void project_DavidAO_datastructure::showUsersSortedByName() {
    std::vector<User> users = userTree.getUsersSortedByName();
    ui.tableUsers->setRowCount(0);
    for (const User& user : users) {
        int row = ui.tableUsers->rowCount();
        ui.tableUsers->insertRow(row);
        ui.tableUsers->setItem(row, 0, new QTableWidgetItem(QString::number(user.getIdentification())));
        ui.tableUsers->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(user.getName())));
        ui.tableUsers->setItem(row, 2, new QTableWidgetItem(QString::number(user.getAge())));
        ui.tableUsers->setItem(row, 3, new QTableWidgetItem(QString::number(user.getCardBalance(), 'f', 2)));
    }
    QMessageBox::information(this, "Exito", "Usuarios ordenados alfabeticamente por nombre");
}

void project_DavidAO_datastructure::addStation() {
    bool ok;
    int id = QInputDialog::getInt(this, "Agregar Estacion", "ID (1-999)", 1, 1, 999, 1, &ok);
    if (!ok) return;
    
    if (id < 1 || id > 999) {
        QMessageBox::warning(this, "Error", "El ID debe estar entre 1 y 999");
        return;
    }
    
    std::vector<Station> existingStations = transportGraph.getStations();
    for (const Station& station : existingStations) {
        if (station.getId() == id) {
            QMessageBox::warning(this, "Error", "Ya existe una estacion con ese ID");
            return;
        }
    }
    
    QString name = QInputDialog::getText(this, "Agregar Estacion", "Nombre de la estacion", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;
    
    if (name.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Error", "El nombre no puede estar vacio");
        return;
    }
    
    double lat = QInputDialog::getDouble(this, "Agregar Estacion", "Latitud (-90 a 90)", 9.9, -90, 90, 6, &ok);
    if (!ok) return;
    
    if (lat < -90 || lat > 90) {
        QMessageBox::warning(this, "Error", "La latitud debe estar entre -90 y 90");
        return;
    }
    
    double lon = QInputDialog::getDouble(this, "Agregar Estacion", "Longitud (-180 a 180)", -84.0, -180, 180, 6, &ok);
    if (!ok) return;
    
    if (lon < -180 || lon > 180) {
        QMessageBox::warning(this, "Error", "La longitud debe estar entre -180 y 180");
        return;
    }
    
    Station station(id, name.toStdString(), lat, lon);
    transportGraph.addStation(station);
    refreshStationTable();
    updateGraphVisualization();
    
    QMessageBox::information(this, "Exito", QString("Estacion '%1' agregada correctamente").arg(name));
}

void project_DavidAO_datastructure::addRoute() {
    if (transportGraph.getStationCount() < 2) {
        QMessageBox::warning(this, "Error", "Se necesitan al menos 2 estaciones para crear una ruta");
        return;
    }
    
    bool ok;
    int from = QInputDialog::getInt(this, "Agregar Ruta", "ID Estacion Origen", 1, 1, 999, 1, &ok);
    if (!ok) return;
    
    Station fromStation = transportGraph.getStation(from);
    if (fromStation.getId() == 0) {
        QMessageBox::warning(this, "Error", "No existe una estacion con ese ID de origen");
        return;
    }
    
    int to = QInputDialog::getInt(this, "Agregar Ruta", "ID Estacion Destino", 1, 1, 999, 1, &ok);
    if (!ok) return;
    
    if (from == to) {
        QMessageBox::warning(this, "Error", "La estacion de origen y destino no pueden ser la misma");
        return;
    }
    
    Station toStation = transportGraph.getStation(to);
    if (toStation.getId() == 0) {
        QMessageBox::warning(this, "Error", "No existe una estacion con ese ID de destino");
        return;
    }
    
    if (transportGraph.hasEdge(from, to)) {
        QMessageBox::warning(this, "Error", "Ya existe una ruta entre estas estaciones");
        return;
    }
    
    double weight = QInputDialog::getDouble(this, "Agregar Ruta", "Distancia o Tiempo (km o min)", 1.0, 0.1, 9999, 1, &ok);
    if (!ok) return;
    
    if (weight <= 0) {
        QMessageBox::warning(this, "Error", "La distancia/tiempo debe ser mayor a 0");
        return;
    }
    
    transportGraph.addEdge(from, to, weight);
    updateGraphVisualization();
    
    QMessageBox::information(this, "Exito", 
        QString("Ruta creada: %1 <-> %2 (Distancia: %3)")
        .arg(QString::fromStdString(fromStation.getName()))
        .arg(QString::fromStdString(toStation.getName()))
        .arg(weight, 0, 'f', 1));
}

void project_DavidAO_datastructure::findShortestPath() {
    if (transportGraph.getStationCount() < 2) {
        QMessageBox::warning(this, "Error", "Se necesitan al menos 2 estaciones para calcular una ruta");
        return;
    }
    
    bool ok;
    int from = QInputDialog::getInt(this, "Ruta Mas Corta (Dijkstra)", 
        "Ingrese el ID de la estacion de ORIGEN:", 1, 1, 999, 1, &ok);
    if (!ok) return;
    
    Station fromStation = transportGraph.getStation(from);
    if (fromStation.getId() == 0) {
        QMessageBox::warning(this, "Error", "No existe una estacion con ese ID de origen");
        return;
    }
    
    int to = QInputDialog::getInt(this, "Ruta Mas Corta (Dijkstra)", 
        QString("De: %1\n\nIngrese el ID de la estacion de DESTINO:")
        .arg(QString::fromStdString(fromStation.getName())), 
        1, 1, 999, 1, &ok);
    if (!ok) return;
    
    if (from == to) {
        QMessageBox::warning(this, "Error", "La estacion de origen y destino no pueden ser la misma");
        return;
    }
    
    Station toStation = transportGraph.getStation(to);
    if (toStation.getId() == 0) {
        QMessageBox::warning(this, "Error", "No existe una estacion con ese ID de destino");
        return;
    }
    
    double distance;
    std::vector<int> path = transportGraph.dijkstra(from, to, distance);
    
    if (path.empty()) {
        QMessageBox::warning(this, "Error", "No existe una ruta conectada entre las estaciones seleccionadas");
        graphVisualizer->clearHighlights();
        return;
    }
    
    QString result = "<h3 style='color: #2196F3;'>Algoritmo de Dijkstra</h3>";
    result += "<p><b>Ruta mas corta encontrada:</b></p>";
    result += "<p style='font-size: 11pt;'>";
    
    for (size_t i = 0; i < path.size(); i++) {
        Station station = transportGraph.getStation(path[i]);
        result += QString("<b style='color: #4CAF50;'>%1. %2</b> (ID: %3)")
            .arg(i + 1)
            .arg(QString::fromStdString(station.getName()))
            .arg(station.getId());
        if (i < path.size() - 1) {
            result += "<br>&darr;<br>";
        }
    }
    result += "</p>";
    result += QString("<p style='background-color: #2d2d2d; padding: 10px; border-radius: 4px;'>"
                     "<b style='color: #ffffff;'>Distancia total:</b> <span style='color: #f44336; font-size: 14pt;'>%1 km</span></p>")
                     .arg(distance, 0, 'f', 2);
    result += QString("<p style='font-size: 9pt; color: #666;'><i>Numero de paradas: %1</i></p>")
                     .arg(path.size());
    
    graphVisualizer->setHighlightedPath(path);
    
    QMessageBox msgBox;
    msgBox.setWindowTitle("Ruta Mas Corta - Dijkstra");
    msgBox.setTextFormat(Qt::RichText);
    msgBox.setText(result);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.exec();
    
    ui.statusBar->showMessage(QString("Ruta calculada: %1 -> %2 (%3 km}")
        .arg(QString::fromStdString(fromStation.getName()))
        .arg(QString::fromStdString(toStation.getName()))
        .arg(distance, 0, 'f', 2), 5000);
}

void project_DavidAO_datastructure::calculateFloydWarshall() {
    if (transportGraph.getStationCount() == 0) {
        QMessageBox::warning(this, "Error", "No hay estaciones en el grafo");
        return;
    }
    
    std::vector<std::vector<double>> distances = transportGraph.floydWarshall();
    
    QString result = "Matriz de distancias mas cortas (Floyd-Warshall):\n\n";
    std::vector<Station> stations = transportGraph.getStations();
    
    result += "     ";
    for (size_t i = 0; i < stations.size(); i++) {
        result += QString("%1\t").arg(stations[i].getId());
    }
    result += "\n";
    
    for (size_t i = 0; i < distances.size(); i++) {
        result += QString("%1:   ").arg(stations[i].getId());
        for (size_t j = 0; j < distances[i].size(); j++) {
            if (distances[i][j] == std::numeric_limits<double>::infinity()) {
                result += "INF\t";
            } else {
                result += QString::number(distances[i][j], 'f', 1) + "\t";
            }
        }
        result += "\n";
    }
    
    QMessageBox::information(this, "Floyd-Warshall", result);
}

void project_DavidAO_datastructure::performBFS() {
    if (transportGraph.getStationCount() == 0) {
        QMessageBox::warning(this, "Error", "No hay estaciones en el grafo");
        return;
    }
    
    bool ok;
    int start = QInputDialog::getInt(this, "BFS", "ID Estacion Inicial", 1, 1, 999, 1, &ok);
    if (!ok) return;
    
    Station startStation = transportGraph.getStation(start);
    if (startStation.getId() == 0) {
        QMessageBox::warning(this, "Error", "No existe una estacion con ese ID");
        return;
    }
    
    std::vector<int> traversal = transportGraph.bfs(start);
    
    if (traversal.empty()) {
        QMessageBox::warning(this, "Error", "No se pudo realizar el recorrido");
        return;
    }
    
    QString result = "Recorrido en Amplitud (BFS):\n\n";
    for (size_t i = 0; i < traversal.size(); i++) {
        Station station = transportGraph.getStation(traversal[i]);
        result += QString::fromStdString(station.getName());
        if (i < traversal.size() - 1) {
            result += " -> ";
        }
    }
    
    graphVisualizer->setHighlightedPath(traversal);
    QMessageBox::information(this, "BFS", result);
}

void project_DavidAO_datastructure::performDFS() {
    if (transportGraph.getStationCount() == 0) {
        QMessageBox::warning(this, "Error", "No hay estaciones en el grafo");
        return;
    }
    
    bool ok;
    int start = QInputDialog::getInt(this, "DFS", "ID Estacion Inicial", 1, 1, 999, 1, &ok);
    if (!ok) return;
    
    Station startStation = transportGraph.getStation(start);
    if (startStation.getId() == 0) {
        QMessageBox::warning(this, "Error", "No existe una estacion con ese ID");
        return;
    }
    
    std::vector<int> traversal = transportGraph.dfs(start);
    
    if (traversal.empty()) {
        QMessageBox::warning(this, "Error", "No se pudo realizar el recorrido");
        return;
    }
    
    QString result = "Recorrido en Profundidad (DFS):\n\n";
    for (size_t i = 0; i < traversal.size(); i++) {
        Station station = transportGraph.getStation(traversal[i]);
        result += QString::fromStdString(station.getName());
        if (i < traversal.size() - 1) {
            result += " -> ";
        }
    }
    
    graphVisualizer->setHighlightedPath(traversal);
    QMessageBox::information(this, "DFS", result);
}

void project_DavidAO_datastructure::calculateKruskal() {
    if (transportGraph.getStationCount() < 2) {
        QMessageBox::warning(this, "Error", "Se necesitan al menos 2 estaciones conectadas para calcular MST");
        return;
    }
    
    std::vector<Edge> mst = transportGraph.kruskal();
    
    if (mst.empty()) {
        QMessageBox::warning(this, "Error", "No se pudo calcular el arbol de expansion minima. Verifique que todas las estaciones esten conectadas");
        return;
    }
    
    QString result = "<h3 style='color: #2196F3;'>Algoritmo de Kruskal</h3>";
    result += "<p><b>Arbol de Expansion Minima (MST):</b></p>";
    result += "<p style='font-size: 10pt;'>";
    
    double totalWeight = 0;
    int edgeNum = 1;
    
    for (const Edge& edge : mst) {
        Station from = transportGraph.getStation(edge.from);
        Station to = transportGraph.getStation(edge.to);
        result += QString("<b>%1.</b> <span style='color: #4CAF50;'>%2</span> &lt;--&gt; <span style='color: #4CAF50;'>%3</span>: <b>%4 km</b><br>")
            .arg(edgeNum++)
            .arg(QString::fromStdString(from.getName()))
            .arg(QString::fromStdString(to.getName()))
            .arg(edge.weight, 0, 'f', 2);
        totalWeight += edge.weight;
    }
    
    result += "</p>";
    result += QString("<p style='background-color: #e8f5e9; padding: 10px; border-radius: 4px;'>"
                     "<b style='color: #000000;'>Distancia total del MST:</b> <span style='color: #2196F3; font-size: 14pt;'>%1 km</span><br>"
                     "<b style='color: #000000;'>Aristas incluidas:</b> <span style='color: #000000;'>%2</span><br>"
                     "<b style='color: #000000;'>Nodos conectados:</b> <span style='color: #000000;'>%3</span></p>")
                     .arg(totalWeight, 0, 'f', 2)
                     .arg(mst.size())
                     .arg(mst.size() + 1);
    
    result += "<p style='font-size: 9pt; color: #666;'><i>El MST conecta todas las estaciones con la minima distancia total posible</i></p>";
    
    graphVisualizer->setHighlightedEdges(mst);
    
    QMessageBox msgBox;
    msgBox.setWindowTitle("Arbol de Expansion Minima - Kruskal");
    msgBox.setTextFormat(Qt::RichText);
    msgBox.setText(result);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.exec();
    
    ui.statusBar->showMessage(QString("MST (Kruskal): %1 aristas, distancia total: %2 km")
        .arg(mst.size())
        .arg(totalWeight, 0, 'f', 2), 5000);
}

void project_DavidAO_datastructure::calculatePrim() {
    if (transportGraph.getStationCount() < 2) {
        QMessageBox::warning(this, "Error", "Se necesitan al menos 2 estaciones conectadas para calcular MST");
        return;
    }
    
    bool ok;
    int start = QInputDialog::getInt(this, "Prim - Arbol de Expansion Minima", 
        "Ingrese el ID de la estacion inicial:", 1, 1, 999, 1, &ok);
    if (!ok) return;
    
    Station startStation = transportGraph.getStation(start);
    if (startStation.getId() == 0) {
        QMessageBox::warning(this, "Error", "No existe una estacion con ese ID");
        return;
    }
    
    std::vector<Edge> mst = transportGraph.prim(start);
    
    if (mst.empty()) {
        QMessageBox::warning(this, "Error", "No se pudo calcular el arbol de expansion minima. Verifique que todas las estaciones esten conectadas");
        return;
    }
    
    QString result = "<h3 style='color: #2196F3;'>Algoritmo de Prim</h3>";
    result += QString("<p><b>Estacion inicial:</b> <span style='color: #4CAF50;'>%1</span></p>")
        .arg(QString::fromStdString(startStation.getName()));
    result += "<p><b>Arbol de Expansion Minima (MST):</b></p>";
    result += "<p style='font-size: 10pt;'>";
    
    double totalWeight = 0;
    int edgeNum = 1;
    
    for (const Edge& edge : mst) {
        Station from = transportGraph.getStation(edge.from);
        Station to = transportGraph.getStation(edge.to);
        result += QString("<b>%1.</b> <span style='color: #4CAF50;'>%2</span> &lt;--&gt; <span style='color: #4CAF50;'>%3</span>: <b>%4 km</b><br>")
            .arg(edgeNum++)
            .arg(QString::fromStdString(from.getName()))
            .arg(QString::fromStdString(to.getName()))
            .arg(edge.weight, 0, 'f', 2);
        totalWeight += edge.weight;
    }
    
    result += "</p>";
    result += QString("<p style='background-color: #e8f5e9; padding: 10px; border-radius: 4px;'>"
                     "<b style='color: #000000;'>Distancia total del MST:</b> <span style='color: #2196F3; font-size: 14pt;'>%1 km</span><br>"
                     "<b style='color: #000000;'>Aristas incluidas:</b> <span style='color: #000000;'>%2</span><br>"
                     "<b style='color: #000000;'>Nodos conectados:</b> <span style='color: #000000;'>%3</span></p>")
                     .arg(totalWeight, 0, 'f', 2)
                     .arg(mst.size())
                     .arg(mst.size() + 1);
    
    result += "<p style='font-size: 9pt; color: #666;'><i>El MST conecta todas las estaciones con la minima distancia total posible</i></p>";
    
    graphVisualizer->setHighlightedEdges(mst);
    
    QMessageBox msgBox;
    msgBox.setWindowTitle("Arbol de Expansion Minima - Prim");
    msgBox.setTextFormat(Qt::RichText);
    msgBox.setText(result);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.exec();
    
    ui.statusBar->showMessage(QString("MST (Prim): %1 aristas, distancia total: %2 km")
        .arg(mst.size())
        .arg(totalWeight, 0, 'f', 2), 5000);
}

void project_DavidAO_datastructure::loadFilesManually() {
    loadData();
    refreshUserTable();
    refreshStationTable();
    updateGraphVisualization();
    QMessageBox::information(this, "Exito", "Archivos cargados correctamente");
}

void project_DavidAO_datastructure::saveFilesManually() {
    saveData();
    QMessageBox::information(this, "Exito", "Archivos guardados correctamente");
}

void project_DavidAO_datastructure::generateReport() {
    std::stringstream report;
    report << "========================================\n";
    report << "REPORTE DEL SISTEMA DE TRANSPORTE\n";
    report << "========================================\n\n";
    
    report << "--- USUARIOS ---\n";
    std::vector<User> users = userTree.getUsersSortedByName();
    report << "Total de usuarios: " << users.size() << "\n\n";
    for (const User& user : users) {
        report << "ID: " << user.getIdentification() 
               << " | Nombre: " << user.getName()
               << " | Edad: " << user.getAge()
               << " | Saldo: $" << std::fixed << std::setprecision(2) 
               << user.getCardBalance() << "\n";
    }
    
    report << "\n--- ESTACIONES ---\n";
    std::vector<Station> stations = transportGraph.getStations();
    report << "Total de estaciones: " << stations.size() << "\n\n";
    for (const Station& station : stations) {
        report << "ID: " << station.getId()
               << " | Nombre: " << station.getName()
               << " | Lat: " << station.getLatitude()
               << " | Lon: " << station.getLongitude() << "\n";
    }
    
    report << "\n--- RUTAS ---\n";
    int routeCount = 0;
    for (size_t i = 0; i < stations.size(); i++) {
        for (size_t j = i + 1; j < stations.size(); j++) {
            if (transportGraph.hasEdge(stations[i].getId(), stations[j].getId())) {
                double weight = transportGraph.getEdgeWeight(stations[i].getId(), stations[j].getId());
                report << stations[i].getName() << " <-> " << stations[j].getName()
                       << ": " << weight << "\n";
                routeCount++;
            }
        }
    }
    report << "\nTotal de rutas: " << routeCount << "\n";
    
    report << "\n========================================\n";
    
    std::string reportStr = report.str();
    fileManager.saveReport(reportStr);
    
    QMessageBox::information(this, "Reporte Generado", 
        "El reporte ha sido generado y guardado en reportes.txt");
}

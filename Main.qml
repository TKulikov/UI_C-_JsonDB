import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs // Нужен для выбора файла

ApplicationWindow {
    id: window
    width: 800
    height: 600
    visible: true
    title: "Data Manager (JSON + MVVM)"

    // Диалог выбора файла
    FileDialog {
        id: fileDialog
        title: "Выберите JSON файл"
        nameFilters: ["JSON files (*.json)"]
        onAccepted: {
            viewModel.load(selectedFile)
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 15

        // --- Блок ввода (ViewModel Properties) ---
        GroupBox {
            title: "Новая запись"
            Layout.fillWidth: true

            RowLayout {
                spacing: 10
                anchors.fill: parent

                TextField {
                    placeholderText: "ID (Генерируется)"
                    text: viewModel.inputId
                    readOnly: true
                    Layout.preferredWidth: 100
                }

                TextField {
                    id: nameField
                    placeholderText: "Введите имя..."
                    Layout.fillWidth: true
                    text: viewModel.inputName
                    // Ручное обновление при вводе
                    onTextChanged: viewModel.inputName = text
                }

                TextField {
                    placeholderText: "Дата"
                    text: viewModel.inputDate
                    readOnly: true
                    Layout.preferredWidth: 150
                }

                Button {
                    text: "Создать ID"
                    onClicked: viewModel.createNewEntry()
                }
            }
        }

        // --- Кнопки управления файлом и строками ---
        RowLayout {
            Layout.fillWidth: true

            Button {
                text: "📂 Открыть файл"
                onClicked: fileDialog.open()
            }

            Item { Layout.fillWidth: true } // Разделитель

            Button {
                text: "➕ Добавить в таблицу"
                highlighted: true
                // Кнопка активна, только если ID сгенерирован и имя не пустое
                enabled: viewModel.inputId !== "" && nameField.text.trim() !== ""
                onClicked: viewModel.commitEntry()
            }

            Button {
                text: "🗑 Удалить"
                palette.buttonText: "red"
                enabled: tableView.currentRow !== -1
                onClicked: viewModel.removeAt(tableView.currentRow)
            }
        }

        // --- Таблица данных ---
        Frame {
            Layout.fillWidth: true
            Layout.fillHeight: true
            padding: 1

            ColumnLayout {
                anchors.fill: parent
                spacing: 0

                HorizontalHeaderView {
                    id: horizontalHeader
                    syncView: tableView
                    Layout.fillWidth: true
                }

                TableView {
                    id: tableView
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: viewModel

                    selectionModel: ItemSelectionModel {
                            model: tableView.model
                        }

                    columnWidthProvider: function (column)
                    {
                        if (column === 0) return 80  // ID узкий
                        if (column === 2) return 150 // Дата фиксированная
                        return tableView.width - 230 // Имя забирает всё оставшееся место
                    }

                    // Важно: при изменении размера окна нужно заставить таблицу пересчитать ширину
                    onWidthChanged: tableView.forceLayout()


                    delegate: Rectangle {
                        implicitHeight: 40
                        implicitWidth: 150
                        border.color: "#e0e0e0"
                        color: row === tableView.currentRow ? "#e3f2fd" : "white"

                        Text {
                                    // Чтобы в разных колонках были разные данные:
                            text: {
                                if (column === 0) return model.id
                                if (column === 1) return model.name
                                return model.date
                            }
                        }

                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                // Выделяем строку через selectionModel
                                tableView.selectionModel.select(
                                            tableView.model.index(row, 0),
                                            ItemSelectionModel.ClearAndSelect | ItemSelectionModel.Rows
                                        )
                                    }
                        }
                    }
                }
            }
        }
    }

    // Подсказка снизу
    footer: ToolBar {
        Label {
            text: "Текущий файл: " + (viewModel.currentFilePath || "не выбран")
            anchors.centerIn: parent
            font.italic: true
            font.pixelSize: 11
        }
    }
}

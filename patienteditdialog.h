#ifndef PATIENTEDITDIALOG_H
#define PATIENTEDITDIALOG_H

#include <QDialog>
#include <QSqlRecord>

class QLineEdit;
class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QSpinBox;

// 新增 / 编辑患者信息对话框
class PatientEditDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PatientEditDialog(const QSqlRecord &record, bool editing,
                               QWidget *parent = nullptr);

    QSqlRecord record() const;

private slots:
    void onSave();
    void onDobChanged();

private:
    QLineEdit      *m_id;
    QLineEdit      *m_name;
    QLineEdit      *m_idCard;
    QComboBox      *m_sex;
    QDateEdit      *m_dob;
    QDoubleSpinBox *m_height;
    QDoubleSpinBox *m_weight;
    QLineEdit      *m_phone;
    QSpinBox       *m_age;

    QSqlRecord m_rec;
    bool       m_editing;
};

#endif // PATIENTEDITDIALOG_H

/****************************************************************************
** Meta object code from reading C++ file 'secondwindow.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../secondwindow.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'secondwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN12secondwindowE_t {};
} // unnamed namespace

template <> constexpr inline auto secondwindow::qt_create_metaobjectdata<qt_meta_tag_ZN12secondwindowE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "secondwindow",
        "on_pushButton_clicked",
        "",
        "on_reload_clicked",
        "on_reload_2_clicked",
        "on_list_itemDoubleClicked",
        "QListWidgetItem*",
        "item",
        "on_search_cliked",
        "on_save_limit_clicked",
        "on_reload_limits_clicked",
        "returnCategory",
        "category",
        "on_save_reminder_clicked",
        "on_reload_reminder_clicked",
        "checkReminder",
        "on_create_wallet_clicked",
        "on_join_wallet_clicked",
        "on_copy_invite_clicked",
        "on_wallet_selected",
        "reloadFamilyWallets",
        "selectId",
        "extractInviteToken",
        "input",
        "spendingWhere",
        "alias",
        "bindSpendingScope",
        "QSqlQuery&",
        "query",
        "updateActiveWalletLabel",
        "attachPersonalSpending",
        "walletId"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'on_pushButton_clicked'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_reload_clicked'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_reload_2_clicked'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_list_itemDoubleClicked'
        QtMocHelpers::SlotData<void(QListWidgetItem *)>(5, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 6, 7 },
        }}),
        // Slot 'on_search_cliked'
        QtMocHelpers::SlotData<void()>(8, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_save_limit_clicked'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_reload_limits_clicked'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'returnCategory'
        QtMocHelpers::SlotData<QString(QString)>(11, 2, QMC::AccessPrivate, QMetaType::QString, {{
            { QMetaType::QString, 12 },
        }}),
        // Slot 'on_save_reminder_clicked'
        QtMocHelpers::SlotData<void()>(13, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_reload_reminder_clicked'
        QtMocHelpers::SlotData<void()>(14, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'checkReminder'
        QtMocHelpers::SlotData<void()>(15, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_create_wallet_clicked'
        QtMocHelpers::SlotData<void()>(16, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_join_wallet_clicked'
        QtMocHelpers::SlotData<void()>(17, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_copy_invite_clicked'
        QtMocHelpers::SlotData<void()>(18, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_wallet_selected'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'reloadFamilyWallets'
        QtMocHelpers::SlotData<void(int)>(20, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 21 },
        }}),
        // Slot 'reloadFamilyWallets'
        QtMocHelpers::SlotData<void()>(20, 2, QMC::AccessPrivate | QMC::MethodCloned, QMetaType::Void),
        // Slot 'extractInviteToken'
        QtMocHelpers::SlotData<QString(const QString &) const>(22, 2, QMC::AccessPrivate, QMetaType::QString, {{
            { QMetaType::QString, 23 },
        }}),
        // Slot 'spendingWhere'
        QtMocHelpers::SlotData<QString(const QString &) const>(24, 2, QMC::AccessPrivate, QMetaType::QString, {{
            { QMetaType::QString, 25 },
        }}),
        // Slot 'spendingWhere'
        QtMocHelpers::SlotData<QString() const>(24, 2, QMC::AccessPrivate | QMC::MethodCloned, QMetaType::QString),
        // Slot 'bindSpendingScope'
        QtMocHelpers::SlotData<void(QSqlQuery &) const>(26, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 27, 28 },
        }}),
        // Slot 'updateActiveWalletLabel'
        QtMocHelpers::SlotData<void()>(29, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'attachPersonalSpending'
        QtMocHelpers::SlotData<void(int)>(30, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 31 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<secondwindow, qt_meta_tag_ZN12secondwindowE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject secondwindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12secondwindowE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12secondwindowE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN12secondwindowE_t>.metaTypes,
    nullptr
} };

void secondwindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<secondwindow *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->on_pushButton_clicked(); break;
        case 1: _t->on_reload_clicked(); break;
        case 2: _t->on_reload_2_clicked(); break;
        case 3: _t->on_list_itemDoubleClicked((*reinterpret_cast<std::add_pointer_t<QListWidgetItem*>>(_a[1]))); break;
        case 4: _t->on_search_cliked(); break;
        case 5: _t->on_save_limit_clicked(); break;
        case 6: _t->on_reload_limits_clicked(); break;
        case 7: { QString _r = _t->returnCategory((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 8: _t->on_save_reminder_clicked(); break;
        case 9: _t->on_reload_reminder_clicked(); break;
        case 10: _t->checkReminder(); break;
        case 11: _t->on_create_wallet_clicked(); break;
        case 12: _t->on_join_wallet_clicked(); break;
        case 13: _t->on_copy_invite_clicked(); break;
        case 14: _t->on_wallet_selected(); break;
        case 15: _t->reloadFamilyWallets((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 16: _t->reloadFamilyWallets(); break;
        case 17: { QString _r = _t->extractInviteToken((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 18: { QString _r = _t->spendingWhere((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 19: { QString _r = _t->spendingWhere();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 20: _t->bindSpendingScope((*reinterpret_cast<std::add_pointer_t<QSqlQuery&>>(_a[1]))); break;
        case 21: _t->updateActiveWalletLabel(); break;
        case 22: _t->attachPersonalSpending((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        default: ;
        }
    }
}

const QMetaObject *secondwindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *secondwindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12secondwindowE_t>.strings))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int secondwindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 23)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 23;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 23)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 23;
    }
    return _id;
}
QT_WARNING_POP

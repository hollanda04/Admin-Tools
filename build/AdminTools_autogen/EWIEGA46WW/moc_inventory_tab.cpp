/****************************************************************************
** Meta object code from reading C++ file 'inventory_tab.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../inventory_tab.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'inventory_tab.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_InventoryTab_t {
    const uint offsetsAndSize[28];
    char stringdata0[149];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_InventoryTab_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_InventoryTab_t qt_meta_stringdata_InventoryTab = {
    {
QT_MOC_LITERAL(0, 12), // "InventoryTab"
QT_MOC_LITERAL(13, 9), // "loadHosts"
QT_MOC_LITERAL(23, 0), // ""
QT_MOC_LITERAL(24, 12), // "onAddClicked"
QT_MOC_LITERAL(37, 19), // "onRefreshAllClicked"
QT_MOC_LITERAL(57, 15), // "onSearchChanged"
QT_MOC_LITERAL(73, 4), // "text"
QT_MOC_LITERAL(78, 12), // "onHostRemove"
QT_MOC_LITERAL(91, 8), // "HostData"
QT_MOC_LITERAL(100, 4), // "data"
QT_MOC_LITERAL(105, 10), // "onHostEdit"
QT_MOC_LITERAL(116, 13), // "onHostRefresh"
QT_MOC_LITERAL(130, 11), // "HostWidget*"
QT_MOC_LITERAL(142, 6) // "widget"

    },
    "InventoryTab\0loadHosts\0\0onAddClicked\0"
    "onRefreshAllClicked\0onSearchChanged\0"
    "text\0onHostRemove\0HostData\0data\0"
    "onHostEdit\0onHostRefresh\0HostWidget*\0"
    "widget"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_InventoryTab[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   56,    2, 0x0a,    1 /* Public */,
       3,    0,   57,    2, 0x08,    2 /* Private */,
       4,    0,   58,    2, 0x08,    3 /* Private */,
       5,    1,   59,    2, 0x08,    4 /* Private */,
       7,    1,   62,    2, 0x08,    6 /* Private */,
      10,    1,   65,    2, 0x08,    8 /* Private */,
      11,    2,   68,    2, 0x08,   10 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    6,
    QMetaType::Void, 0x80000000 | 8,    9,
    QMetaType::Void, 0x80000000 | 8,    9,
    QMetaType::Void, 0x80000000 | 8, 0x80000000 | 12,    9,   13,

       0        // eod
};

void InventoryTab::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<InventoryTab *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->loadHosts(); break;
        case 1: _t->onAddClicked(); break;
        case 2: _t->onRefreshAllClicked(); break;
        case 3: _t->onSearchChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 4: _t->onHostRemove((*reinterpret_cast< std::add_pointer_t<HostData>>(_a[1]))); break;
        case 5: _t->onHostEdit((*reinterpret_cast< std::add_pointer_t<HostData>>(_a[1]))); break;
        case 6: _t->onHostRefresh((*reinterpret_cast< std::add_pointer_t<HostData>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<HostWidget*>>(_a[2]))); break;
        default: ;
        }
    }
}

const QMetaObject InventoryTab::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_InventoryTab.offsetsAndSize,
    qt_meta_data_InventoryTab,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_InventoryTab_t
, QtPrivate::TypeAndForceComplete<InventoryTab, std::true_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QString &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const HostData &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const HostData &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const HostData &, std::false_type>, QtPrivate::TypeAndForceComplete<HostWidget *, std::false_type>


>,
    nullptr
} };


const QMetaObject *InventoryTab::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *InventoryTab::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_InventoryTab.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int InventoryTab::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 7;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

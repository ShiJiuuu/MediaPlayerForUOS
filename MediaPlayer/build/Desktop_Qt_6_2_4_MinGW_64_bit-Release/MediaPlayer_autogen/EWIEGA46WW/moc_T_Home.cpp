/****************************************************************************
** Meta object code from reading C++ file 'T_Home.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../T_Home.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'T_Home.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_T_Home_t {
    const uint offsetsAndSize[28];
    char stringdata0[199];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_T_Home_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_T_Home_t qt_meta_stringdata_T_Home = {
    {
QT_MOC_LITERAL(0, 6), // "T_Home"
QT_MOC_LITERAL(7, 19), // "elaScreenNavigation"
QT_MOC_LITERAL(27, 0), // ""
QT_MOC_LITERAL(28, 26), // "elaBaseComponentNavigation"
QT_MOC_LITERAL(55, 18), // "elaSceneNavigation"
QT_MOC_LITERAL(74, 17), // "elaCardNavigation"
QT_MOC_LITERAL(92, 17), // "elaIconNavigation"
QT_MOC_LITERAL(110, 18), // "tableDoubleClicked"
QT_MOC_LITERAL(129, 11), // "QModelIndex"
QT_MOC_LITERAL(141, 5), // "index"
QT_MOC_LITERAL(147, 20), // "onTableDoubleClicked"
QT_MOC_LITERAL(168, 14), // "selectTableRow"
QT_MOC_LITERAL(183, 8), // "QWidget*"
QT_MOC_LITERAL(192, 6) // "parent"

    },
    "T_Home\0elaScreenNavigation\0\0"
    "elaBaseComponentNavigation\0"
    "elaSceneNavigation\0elaCardNavigation\0"
    "elaIconNavigation\0tableDoubleClicked\0"
    "QModelIndex\0index\0onTableDoubleClicked\0"
    "selectTableRow\0QWidget*\0parent"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_T_Home[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       2,   80, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   62,    2, 0x06,    1 /* Public */,
       3,    0,   63,    2, 0x06,    2 /* Public */,
       4,    0,   64,    2, 0x06,    3 /* Public */,
       5,    0,   65,    2, 0x06,    4 /* Public */,
       6,    0,   66,    2, 0x06,    5 /* Public */,
       7,    1,   67,    2, 0x06,    6 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      10,    1,   70,    2, 0x08,    8 /* Private */,
      11,    1,   73,    2, 0x0a,   10 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 8,    9,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 8,    9,
    QMetaType::Void, QMetaType::Int,    9,

 // constructors: parameters
    0x80000000 | 2, 0x80000000 | 12,   13,
    0x80000000 | 2,

 // constructors: name, argc, parameters, tag, flags, initial metatype offsets
       0,    1,   76,    2, 0x0e,   12 /* Public */,
       0,    0,   79,    2, 0x2e,   13 /* Public | MethodCloned */,

       0        // eod
};

void T_Home::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::CreateInstance) {
        switch (_id) {
        case 0: { T_Home *_r = new T_Home((*reinterpret_cast< std::add_pointer_t<QWidget*>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QObject**>(_a[0]) = _r; } break;
        case 1: { T_Home *_r = new T_Home();
            if (_a[0]) *reinterpret_cast<QObject**>(_a[0]) = _r; } break;
        default: break;
        }
    } else if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<T_Home *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->elaScreenNavigation(); break;
        case 1: _t->elaBaseComponentNavigation(); break;
        case 2: _t->elaSceneNavigation(); break;
        case 3: _t->elaCardNavigation(); break;
        case 4: _t->elaIconNavigation(); break;
        case 5: _t->tableDoubleClicked((*reinterpret_cast< std::add_pointer_t<QModelIndex>>(_a[1]))); break;
        case 6: _t->onTableDoubleClicked((*reinterpret_cast< std::add_pointer_t<QModelIndex>>(_a[1]))); break;
        case 7: _t->selectTableRow((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (T_Home::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&T_Home::elaScreenNavigation)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (T_Home::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&T_Home::elaBaseComponentNavigation)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (T_Home::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&T_Home::elaSceneNavigation)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (T_Home::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&T_Home::elaCardNavigation)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (T_Home::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&T_Home::elaIconNavigation)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (T_Home::*)(const QModelIndex & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&T_Home::tableDoubleClicked)) {
                *result = 5;
                return;
            }
        }
    }
}

const QMetaObject T_Home::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_T_Home.offsetsAndSize,
    qt_meta_data_T_Home,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_T_Home_t
, QtPrivate::TypeAndForceComplete<T_Home, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QModelIndex &, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QModelIndex &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>

, QtPrivate::TypeAndForceComplete<QWidget *, std::false_type>
>,
    nullptr
} };


const QMetaObject *T_Home::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *T_Home::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_T_Home.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int T_Home::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void T_Home::elaScreenNavigation()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void T_Home::elaBaseComponentNavigation()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void T_Home::elaSceneNavigation()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void T_Home::elaCardNavigation()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void T_Home::elaIconNavigation()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void T_Home::tableDoubleClicked(const QModelIndex & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

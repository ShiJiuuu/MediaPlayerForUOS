/****************************************************************************
** Meta object code from reading C++ file 'T_BottomWidget.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../T_BottomWidget.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'T_BottomWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_T_BottomWidget_t {
    const uint offsetsAndSize[22];
    char stringdata0[187];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_T_BottomWidget_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_T_BottomWidget_t qt_meta_stringdata_T_BottomWidget = {
    {
QT_MOC_LITERAL(0, 14), // "T_BottomWidget"
QT_MOC_LITERAL(15, 16), // "selectTableIndex"
QT_MOC_LITERAL(32, 0), // ""
QT_MOC_LITERAL(33, 5), // "index"
QT_MOC_LITERAL(39, 19), // "volumeButtonClicked"
QT_MOC_LITERAL(59, 18), // "volumeButtonExited"
QT_MOC_LITERAL(78, 19), // "volumeButtonHovered"
QT_MOC_LITERAL(98, 19), // "onPlayButtonClicked"
QT_MOC_LITERAL(118, 22), // "onForwardButtonClicked"
QT_MOC_LITERAL(141, 23), // "onBackwardButtonClicked"
QT_MOC_LITERAL(165, 21) // "onVolumeButtonClicked"

    },
    "T_BottomWidget\0selectTableIndex\0\0index\0"
    "volumeButtonClicked\0volumeButtonExited\0"
    "volumeButtonHovered\0onPlayButtonClicked\0"
    "onForwardButtonClicked\0onBackwardButtonClicked\0"
    "onVolumeButtonClicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_T_BottomWidget[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   62,    2, 0x06,    1 /* Public */,
       4,    0,   65,    2, 0x06,    3 /* Public */,
       5,    0,   66,    2, 0x06,    4 /* Public */,
       6,    0,   67,    2, 0x06,    5 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       7,    0,   68,    2, 0x08,    6 /* Private */,
       8,    0,   69,    2, 0x08,    7 /* Private */,
       9,    0,   70,    2, 0x08,    8 /* Private */,
      10,    0,   71,    2, 0x08,    9 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void T_BottomWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<T_BottomWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->selectTableIndex((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->volumeButtonClicked(); break;
        case 2: _t->volumeButtonExited(); break;
        case 3: _t->volumeButtonHovered(); break;
        case 4: _t->onPlayButtonClicked(); break;
        case 5: _t->onForwardButtonClicked(); break;
        case 6: _t->onBackwardButtonClicked(); break;
        case 7: _t->onVolumeButtonClicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (T_BottomWidget::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&T_BottomWidget::selectTableIndex)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (T_BottomWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&T_BottomWidget::volumeButtonClicked)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (T_BottomWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&T_BottomWidget::volumeButtonExited)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (T_BottomWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&T_BottomWidget::volumeButtonHovered)) {
                *result = 3;
                return;
            }
        }
    }
}

const QMetaObject T_BottomWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_T_BottomWidget.offsetsAndSize,
    qt_meta_data_T_BottomWidget,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_T_BottomWidget_t
, QtPrivate::TypeAndForceComplete<T_BottomWidget, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *T_BottomWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *T_BottomWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_T_BottomWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int T_BottomWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void T_BottomWidget::selectTableIndex(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void T_BottomWidget::volumeButtonClicked()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void T_BottomWidget::volumeButtonExited()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void T_BottomWidget::volumeButtonHovered()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

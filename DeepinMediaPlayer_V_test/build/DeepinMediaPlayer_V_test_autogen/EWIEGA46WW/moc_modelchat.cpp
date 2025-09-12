/****************************************************************************
** Meta object code from reading C++ file 'modelchat.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../modelchat.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'modelchat.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ModelChat_t {
    const uint offsetsAndSize[24];
    char stringdata0[129];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_ModelChat_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_ModelChat_t qt_meta_stringdata_ModelChat = {
    {
QT_MOC_LITERAL(0, 9), // "ModelChat"
QT_MOC_LITERAL(10, 13), // "video_cut_req"
QT_MOC_LITERAL(24, 0), // ""
QT_MOC_LITERAL(25, 24), // "on_connectButton_clicked"
QT_MOC_LITERAL(50, 21), // "on_sendButton_clicked"
QT_MOC_LITERAL(72, 10), // "chat_start"
QT_MOC_LITERAL(83, 7), // "chat_fn"
QT_MOC_LITERAL(91, 11), // "add_chatbox"
QT_MOC_LITERAL(103, 3), // "msg"
QT_MOC_LITERAL(107, 4), // "role"
QT_MOC_LITERAL(112, 12), // "change_theme"
QT_MOC_LITERAL(125, 3) // "idx"

    },
    "ModelChat\0video_cut_req\0\0"
    "on_connectButton_clicked\0on_sendButton_clicked\0"
    "chat_start\0chat_fn\0add_chatbox\0msg\0"
    "role\0change_theme\0idx"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ModelChat[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   62,    2, 0x06,    1 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       3,    0,   63,    2, 0x0a,    2 /* Public */,
       4,    0,   64,    2, 0x0a,    3 /* Public */,
       5,    0,   65,    2, 0x0a,    4 /* Public */,
       6,    1,   66,    2, 0x0a,    5 /* Public */,
       7,    2,   69,    2, 0x0a,    7 /* Public */,
       7,    1,   74,    2, 0x2a,   10 /* Public | MethodCloned */,
      10,    1,   77,    2, 0x0a,   12 /* Public */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::QString, QMetaType::Int,    8,    9,
    QMetaType::Void, QMetaType::QString,    8,
    QMetaType::Void, QMetaType::Int,   11,

       0        // eod
};

void ModelChat::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ModelChat *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->video_cut_req(); break;
        case 1: _t->on_connectButton_clicked(); break;
        case 2: _t->on_sendButton_clicked(); break;
        case 3: _t->chat_start(); break;
        case 4: _t->chat_fn((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->add_chatbox((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 6: _t->add_chatbox((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 7: _t->change_theme((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ModelChat::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModelChat::video_cut_req)) {
                *result = 0;
                return;
            }
        }
    }
}

const QMetaObject ModelChat::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_ModelChat.offsetsAndSize,
    qt_meta_data_ModelChat,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_ModelChat_t
, QtPrivate::TypeAndForceComplete<ModelChat, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QString &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QString, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QString, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>


>,
    nullptr
} };


const QMetaObject *ModelChat::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ModelChat::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ModelChat.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ModelChat::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void ModelChat::video_cut_req()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

/****************************************************************************
** Meta object code from reading C++ file 'LayerTab.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../widgets/LayerTab/LayerTab.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'LayerTab.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_LayerTab_t {
    QByteArrayData data[11];
    char stringdata0[177];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_LayerTab_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_LayerTab_t qt_meta_stringdata_LayerTab = {
    {
QT_MOC_LITERAL(0, 0, 8), // "LayerTab"
QT_MOC_LITERAL(1, 9, 13), // "layerSelected"
QT_MOC_LITERAL(2, 23, 0), // ""
QT_MOC_LITERAL(3, 24, 5), // "index"
QT_MOC_LITERAL(4, 30, 17), // "requestToAddLayer"
QT_MOC_LITERAL(5, 48, 20), // "requestToRemoveLayer"
QT_MOC_LITERAL(6, 69, 20), // "requestToMoveLayerUp"
QT_MOC_LITERAL(7, 90, 22), // "requestToMoveLayerDown"
QT_MOC_LITERAL(8, 113, 24), // "requestToChangeLayerMode"
QT_MOC_LITERAL(9, 138, 27), // "requestToChangeLayerOpacity"
QT_MOC_LITERAL(10, 166, 10) // "newOpacity"

    },
    "LayerTab\0layerSelected\0\0index\0"
    "requestToAddLayer\0requestToRemoveLayer\0"
    "requestToMoveLayerUp\0requestToMoveLayerDown\0"
    "requestToChangeLayerMode\0"
    "requestToChangeLayerOpacity\0newOpacity"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_LayerTab[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       7,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   49,    2, 0x06 /* Public */,
       4,    1,   52,    2, 0x06 /* Public */,
       5,    1,   55,    2, 0x06 /* Public */,
       6,    1,   58,    2, 0x06 /* Public */,
       7,    1,   61,    2, 0x06 /* Public */,
       8,    1,   64,    2, 0x06 /* Public */,
       9,    1,   67,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,   10,

       0        // eod
};

void LayerTab::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<LayerTab *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->layerSelected((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->requestToAddLayer((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->requestToRemoveLayer((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->requestToMoveLayerUp((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 4: _t->requestToMoveLayerDown((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 5: _t->requestToChangeLayerMode((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 6: _t->requestToChangeLayerOpacity((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (LayerTab::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LayerTab::layerSelected)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (LayerTab::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LayerTab::requestToAddLayer)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (LayerTab::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LayerTab::requestToRemoveLayer)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (LayerTab::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LayerTab::requestToMoveLayerUp)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (LayerTab::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LayerTab::requestToMoveLayerDown)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (LayerTab::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LayerTab::requestToChangeLayerMode)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (LayerTab::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LayerTab::requestToChangeLayerOpacity)) {
                *result = 6;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject LayerTab::staticMetaObject = { {
    QMetaObject::SuperData::link<QGroupBox::staticMetaObject>(),
    qt_meta_stringdata_LayerTab.data,
    qt_meta_data_LayerTab,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *LayerTab::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *LayerTab::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_LayerTab.stringdata0))
        return static_cast<void*>(this);
    return QGroupBox::qt_metacast(_clname);
}

int LayerTab::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QGroupBox::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void LayerTab::layerSelected(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void LayerTab::requestToAddLayer(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void LayerTab::requestToRemoveLayer(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void LayerTab::requestToMoveLayerUp(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void LayerTab::requestToMoveLayerDown(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void LayerTab::requestToChangeLayerMode(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void LayerTab::requestToChangeLayerOpacity(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

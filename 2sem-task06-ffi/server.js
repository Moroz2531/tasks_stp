const express = require('express');
const path = require('path');
const ffi = require('ffi-napi');
const ref = require('ref-napi');

const app = express();
const PORT = 3000;

// Middleware
app.use(express.json());
app.use(express.static('public'));

// Для непрозрачных структур используем void* 
const RoutePtr = ref.refType(ref.types.void);
const PointPtr = ref.refType(ref.types.void);
const InstructionPtr = ref.refType(ref.types.void);
const DataPtr = ref.refType(ref.types.void);

// Загрузка библиотеки
const lib = ffi.Library('./instructions', {  // укажите путь к вашей библиотеке
    'route_new': [RoutePtr, []],
    'route_new_set': [RoutePtr, [PointPtr]],
    'route_delete': ['void', [RoutePtr]],
    'route_run': ['void', [RoutePtr]],
    'route_pop_inst': ['void', [RoutePtr]],
    'route_push_inst': ['void', [RoutePtr, InstructionPtr]],
    'route_get_data': [DataPtr, [RoutePtr]],
    
    'inst_start_new': [InstructionPtr, []],
    'inst_finish_new': [InstructionPtr, []],
    'inst_turn_new': [InstructionPtr, ['int']],
    'inst_ringroad_new': [InstructionPtr, ['int', 'int']],
    'inst_forward_new': [InstructionPtr, ['double']],
    'inst_delete': ['void', [InstructionPtr]],
    
    'data_new': [DataPtr, []],
    'data_delete': ['void', [DataPtr]],
    'data_get_coord': [PointPtr, [DataPtr]],
    'data_get_deg': ['int', [DataPtr]],
    'data_check_run': ['int', [DataPtr]],
    
    'point_new': [PointPtr, []],
    'point_new_set': [PointPtr, ['double', 'double']],
    'point_delete': ['void', [PointPtr]],
    'point_set_x_y': ['void', [PointPtr, 'double', 'double']],
    'point_get_x': ['double', [PointPtr]],
    'point_get_y': ['double', [PointPtr]]
});

// API endpoint для запуска маршрута
app.get('/api/run-route', (req, res) => {
    try {
        const point = lib.point_new();
        const route = lib.route_new_set(point);
        
        lib.route_push_inst(route, lib.inst_start_new());
        lib.route_push_inst(route, lib.inst_forward_new(2));
        lib.route_push_inst(route, lib.inst_turn_new(45));
        lib.route_push_inst(route, lib.inst_forward_new(2));
        lib.route_push_inst(route, lib.inst_ringroad_new(3, 4));
        lib.route_push_inst(route, lib.inst_forward_new(2));
        lib.route_push_inst(route, lib.inst_ringroad_new(3, 4));
        lib.route_push_inst(route, lib.inst_forward_new(2));
        lib.route_push_inst(route, lib.inst_ringroad_new(3, 4));
        lib.route_push_inst(route, lib.inst_forward_new(2));
        lib.route_push_inst(route, lib.inst_turn_new(0));
        lib.route_push_inst(route, lib.inst_forward_new(-2.1));
        lib.route_push_inst(route, lib.inst_finish_new());

        const allPositions = [];
        for (;;) {
            lib.route_run(route);
            const data = lib.route_get_data(route);
            if (!data || data.isNull()) break;
            if (lib.data_check_run(data) === 0) break;
            
            const coord = lib.data_get_coord(data);
            const x = lib.point_get_x(coord);
            const y = lib.point_get_y(coord);
            allPositions.push({ x, y });
        }
        
        lib.route_delete(route);
        lib.point_delete(point);
        
        res.json({ success: true, positions: allPositions });
    } catch (err) {
        console.error('Error:', err);
        res.status(500).json({ success: false, error: err.message });
    }
});

app.listen(PORT, () => {
    console.log(`Server running at http://localhost:${PORT}`);
});
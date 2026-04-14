const http = require('http');
const ffi = require('ffi-napi');

const myMath = ffi.Library('./instructions-c', {
    'add': ['int', ['int', 'int']],
    'mult': ['int', ['int', 'int']],
    'greet': ['void', ['string']]
});

http.createServer((req, res) => {
    const result = myMath.add(5, 3);
    res.writeHead(200, {'Content-Type': 'text/html'});
    res.end(`
        <div id="output">Result: ${result}</div>
    `);
}).listen(3000);

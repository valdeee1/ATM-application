var express = require('express');
var path = require('path');
var cookieParser = require('cookie-parser');
var logger = require('morgan');

var indexRouter = require('./routes/index');
var usersRouter = require('./routes/users');
var asiakasRouter = require('./routes/asiakas');
var pankkitiliRouter = require('./routes/pankkitili');
var luottotiliRouter = require('./routes/luottotili');
var tilitapahtumaRouter = require('./routes/tilitapahtumat');
var korttiRouter = require('./routes/kortti');
var loginRouter = require('./routes/login');
var addNewAsiakasWithKorttiRouter = require('./routes/asiakas');
var addFullClientRouter = require('./routes/asiakas');


var app = express();

app.use(logger('dev'));
app.use(express.json());
app.use(express.urlencoded({ extended: false }));
app.use(cookieParser());
app.use(express.static(path.join(__dirname, 'public')));

app.use('/', indexRouter);
app.use('/users', usersRouter);
app.use('/asiakas', asiakasRouter);
app.use('/pankkitili', pankkitiliRouter);
app.use('/luottotili', luottotiliRouter);
app.use('/tilitapahtumat', tilitapahtumaRouter);
app.use('/kortti', korttiRouter);
app.use('/login', loginRouter);
app.use('/addNewAsiakasWithKortti', addNewAsiakasWithKorttiRouter);
app.use('/addFullClient', addFullClientRouter);


module.exports = app;

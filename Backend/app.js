var express = require('express');
var path = require('path');
var cookieParser = require('cookie-parser');
var logger = require('morgan');
var jwt = require('jsonwebtoken');

var asiakasRouter = require('./routes/asiakas');
var pankkitiliRouter = require('./routes/pankkitili');
var luottotiliRouter = require('./routes/luottotili');
var tilitapahtumaRouter = require('./routes/tilitapahtumat');
var korttiRouter = require('./routes/kortti');
var loginRouter = require('./routes/login');
var addClientRouter = require('./routes/addclient');

var app = express();

app.use(logger('dev'));
app.use(express.json());
app.use(express.urlencoded({ extended: false }));
app.use(cookieParser());
app.use(express.static(path.join(__dirname, 'public')));

app.use('/login', loginRouter);
app.use('/addclient', authenticateToken, addClientRouter);
app.use('/asiakas', authenticateToken, asiakasRouter);
app.use('/pankkitili', authenticateToken, pankkitiliRouter);
app.use('/luottotili', authenticateToken, luottotiliRouter);
app.use('/tilitapahtumat', authenticateToken, tilitapahtumaRouter);
app.use('/kortti', authenticateToken, korttiRouter);


function authenticateToken(req, res, next) {

    const authHeader = req.headers['authorization']
    const token = authHeader && authHeader.split(' ')[1]
    const ADMIN_TOKEN = process.env.ADMIN_TOKEN


    if (token === ADMIN_TOKEN) {
      req.user = { role: "admin" };
      return next();
    }
  
    if (token == null && token != ADMIN_TOKEN) return res.sendStatus(401);
      
     if (token === ADMIN_TOKEN) {
       req.user = { role: "admin" };
       return next();
     }
  
    jwt.verify(token, process.env.MY_TOKEN, function(err, user) {
  
      if (err) return res.sendStatus(403)

      req.user = user
  
      next()
    })

  }
	

module.exports = app;

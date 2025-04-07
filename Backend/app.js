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
var addNewAsiakasWithKorttiRouter = require('./routes/asiakas');
var addFullClientRouter = require('./routes/asiakas');


var app = express();

app.use(logger('dev'));
app.use(express.json());
app.use(express.urlencoded({ extended: false }));
app.use(cookieParser());
app.use(express.static(path.join(__dirname, 'public')));

app.use('/addFullClient', authenticateToken,addFullClientRouter);
app.use('/login', authenticateToken, loginRouter);
app.use('/asiakas', authenticateToken, asiakasRouter);
app.use('/pankkitili', authenticateToken, pankkitiliRouter);
app.use('/luottotili', authenticateToken, luottotiliRouter);
app.use('/tilitapahtumat', authenticateToken, tilitapahtumaRouter);
app.use('/kortti', authenticateToken, korttiRouter);
app.use('/addNewAsiakasWithKortti', authenticateToken, addNewAsiakasWithKorttiRouter);


function authenticateToken(req, res, next) {
      // Ohita autentikointi tietyille reiteille
      const publicRoutes = ['/addFullClient', '/login'];
      if (publicRoutes.includes(req.path)) {
          console.log(`Autentikointi ohitettu reitille: ${req.path}`);
          return next(); // Jatka ilman autentikointia
      }
    const authHeader = req.headers['authorization']
    const token = authHeader && authHeader.split(' ')[1]
  
    console.log("token = "+token);
    if (token == null) return res.sendStatus(401)
  
    jwt.verify(token, process.env.MY_TOKEN, function(err, user) {
  
      if (err) return res.sendStatus(403)

      req.user = user
  
      next()
    })
  }
	

module.exports = app;

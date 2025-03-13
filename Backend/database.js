const mysql = require('mysql2');
const connection = mysql.createPool({
  host: 'localhost',
  user: 'valtteri',
  password: 'yykaakoonee',
  database: 'pankki'
});
module.exports = connection;
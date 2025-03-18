const mysql = require('mysql2');
const connection = mysql.createPool({
  host: 'localhost',
  user: 'kayttaja',
  password: 'yksikaksi',
  database: 'pankki'
});
module.exports = connection;
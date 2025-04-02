const db = require('../database.js');

const login={
  checkPin: function(sarjanumero, callback) {
      return db.query('SELECT pinkoodi FROM kortti WHERE sarjanumero = ?',[sarjanumero], callback); 
    },
  getName: function(sarjanumero, callback){
    return db.query('SELECT etunimi, sukunimi, asiakas.idasiakas FROM asiakas JOIN kortti ON kortti.idasiakas = asiakas.idasiakas WHERE kortti.sarjanumero = ?',[sarjanumero], callback);
  }

};
          
module.exports = login;
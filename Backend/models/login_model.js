const db = require('../database.js');

const login={
  checkPin: function(sarjanumero, callback) {
      return db.query('SELECT pinkoodi FROM kortti WHERE sarjanumero = ?',[sarjanumero], callback); 
    },
  getName: function(sarjanumero, callback){
    return db.query('SELECT etunimi, sukunimi, asiakas.idasiakas FROM asiakas JOIN kortti ON kortti.idasiakas = asiakas.idasiakas WHERE kortti.sarjanumero = ?',[sarjanumero], callback);
  },
    getAccounts: function (sarjanumero, callback) {
    return db.query(
      `SELECT 
        CASE WHEN EXISTS (
          SELECT 1 FROM pankkitili 
          JOIN kortti ON pankkitili.idkortti = kortti.idkortti 
          WHERE sarjanumero = ?
        ) THEN 1 ELSE 0 END AS pankkitili_olemassa, 
        CASE WHEN EXISTS (
          SELECT 1 FROM luottotili 
          JOIN kortti ON luottotili.idkortti = kortti.idkortti 
          WHERE sarjanumero = ?
        ) THEN 1 ELSE 0 END AS luottotili_olemassa;`,
      [sarjanumero, sarjanumero],
      callback
    );
  },
};
          
module.exports = login;
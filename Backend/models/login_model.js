const db = require('../database.js');

const login={
  checkPin: function(sarjanumero, callback) {
      return db.query('SELECT pinkoodi FROM kortti WHERE sarjanumero = ?',[sarjanumero], callback); 
    }
};
          
module.exports = login;
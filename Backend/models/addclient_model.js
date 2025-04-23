const db=require('../database.js');
const bcrypt = require('bcryptjs');
const saltRounds = 10;

const addClient={
addFullClient(newData,callback){
    bcrypt.hash(newData.pinkoodi, saltRounds, function(err ,hash){
        return db.query('CALL addFullClient(?,?,?,?,?,?,?,?,?)',
        [newData.etunimi, newData.sukunimi, newData.osoite, newData.puhelinnumero, hash, newData.sarjanumero, newData.ptilisaldo, newData.ltilisaldo, newData.luottoraja],callback);
})
},
addPankkiClient(newData,callback){
    bcrypt.hash(newData.pinkoodi, saltRounds, function(err ,hash){
        return db.query('CALL addPankkiClient(?,?,?,?,?,?,?)',
        [newData.etunimi, newData.sukunimi, newData.osoite, newData.puhelinnumero, hash, newData.sarjanumero, newData.ptilisaldo],callback);
})
},
addLuottoClient(newData,callback){
    bcrypt.hash(newData.pinkoodi, saltRounds, function(err ,hash){
        return db.query('CALL addLuottoClient(?,?,?,?,?,?,?,?)',
        [newData.etunimi, newData.sukunimi, newData.osoite, newData.puhelinnumero, hash, newData.sarjanumero, newData.ltilisaldo, newData.luottoraja],callback);
})
}
}
module.exports=addClient;
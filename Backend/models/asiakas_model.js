const db=require('../database.js');
const bcrypt = require('bcryptjs');
const saltRounds = 10;

const asiakas={
    getAll(callback){
        return db.query('SELECT * FROM asiakas',callback);
    },
    getById(id, callback){
        return db.query('SELECT etunimi, sukunimi FROM asiakas WHERE idasiakas=?',[id],callback);
    },
    add(newAsiakas,callback){
        return db.query('INSERT INTO asiakas(etunimi, sukunimi) VALUES(?,?)',[newAsiakas.etunimi, newAsiakas.sukunimi],callback);
    },
    update(id,newData,callback){
        return db.query('UPDATE asiakas SET etunimi=?, sukunimi=? WHERE idasiakas=?',
            [newData.etunimi, newData.sukunimi, id],callback
        );
    },
    delete(id,callback){
        return db.query('DELETE FROM asiakas WHERE idasiakas=?',
            [id],callback
        );
    },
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
module.exports=asiakas;
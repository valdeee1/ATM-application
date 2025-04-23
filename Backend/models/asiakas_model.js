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
    }
}
module.exports=asiakas;
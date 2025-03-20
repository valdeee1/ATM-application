const db=require('../database.js');
const bcrypt = require('bcryptjs');

const saltRounds = 10;
const kortti={
    getAll(callback){
        return db.query('SELECT * FROM kortti',callback);
    },
    getById(id, callback){
        return db.query('SELECT * FROM asiakas WHERE idkortti=?',[id],callback);
    },
    add(newKortti,callback){
        bcrypt.hash(newKortti.pinkoodi, saltRounds, function(err, hash){
            return db.query('INSERT INTO kortti(pinkoodi, sarjanumero, idasiakas) VALUES(?,?,?)',[hash, newKortti.sarjanumero, newKortti.idasiakas],callback);
        })
    },
    update(id,newData,callback){
        bcrypt.hash(newData.pinkoodi, saltRounds, function(err, hash){
            return db.query('UPDATE kortti SET pinkoodi=?, sarjanumero=?, idasiakas=? WHERE idkortti=?',
                [hash, newData.sarjanumero, newData.idasiakas, id],callback
            );
        })

    },
    delete(id,callback){
        return db.query('DELETE FROM kortti WHERE idkortti=?',
            [id],callback
        );
    }
}

module.exports=kortti;
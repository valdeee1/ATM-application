const db=require('../database.js');

const kortti={
    getAll(callback){
        return db.query('SELECT * FROM kortti',callback);
    },
    getById(id, callback){
        return db.query('SELECT * FROM asiakas WHERE idkortti=?',[id],callback);
    },
    add(newKortti,callback){
        return db.query('INSERT INTO kortti(pinkoodi, sarjanumero, idasiakas) VALUES(?,?,?)',[newKortti.pinkoodi, newKortti.sarjanumero, newKortti.idasiakas],callback);
    },
    update(id,newData,callback){
        return db.query('UPDATE kortti SET pinkoodi=?, sarjanumero=?, idasiakas=? WHERE idkortti=?',
            [newData.pinkoodi, newData.sarjanumero, newData.idasiakas, id],callback
        );
    },
    delete(id,callback){
        return db.query('DELETE FROM kortti WHERE idkortti=?',
            [id],callback
        );
    }
}

module.exports=kortti;
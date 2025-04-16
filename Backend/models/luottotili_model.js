const db=require('../database.js');

const luottotili={
    getAll(callback){
        return db.query('SELECT * FROM luottotili',callback);
    },
    getById(id, callback){
        return db.query('SELECT * FROM luottotili WHERE idasiakas=?',[id],callback);
    },
    getLuottoraja(id, callback){
        return db.query('SELECT luottoraja FROM luottotili WHERE idasiakas=?',[id],callback);
    },
    add(newLuottotili,callback){
        return db.query('INSERT INTO luottotili(saldo, luottoraja, idkortti, idasiakas) VALUES(?,?,?,?)',[newLuottotili.saldo, newLuottotili.luottoraja, newLuottotili.idkortti, newLuottotili.idasiakas],callback);
    },
    update(id,newData,callback){
        return db.query('UPDATE luottotili SET saldo=?, luottoraja=?, idkortti=?, idasiakas=? WHERE idasiakas=?',
            [newData.saldo, newData.luottoraja, newData.idkortti, newData.idasiakas, id],callback
        );
    },
    delete(id,callback){
        return db.query('DELETE FROM asiakas WHERE idkortti=?',
            [id],callback
        );
    }
}

module.exports=luottotili;
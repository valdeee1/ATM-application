const db=require('../database.js');

const pankkitili={
    getAll(callback){
        return db.query('SELECT * FROM pankkitili',callback);
    },
    getById(id, callback){
        return db.query('SELECT * FROM pankkitili WHERE idpankkitili=?',[id],callback);
    },
    add(newPankkitili,callback){
        return db.query('INSERT INTO pankkitili(saldo, idkortti, idasiakas) VALUES(?,?,?)',[newPankkitili.saldo, newPankkitili.idkortti, newPankkitili.idasiakas],callback);
    },
    update(id,newData,callback){
        return db.query('UPDATE pankkitili SET saldo=?, idkortti=?, idasiakas=? WHERE idpankkitili=?',
            [newData.saldo, newData.idkortti, newData.idasiakas, id],callback
        );
    },
    delete(id,callback){
        return db.query('DELETE FROM pankkitili WHERE idpankkitili=?',
            [id],callback
        );
    }
}

module.exports=pankkitili;
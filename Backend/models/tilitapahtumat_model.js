const db=require('../database.js');

const tilitapahtumat={
    getAll(callback){
        return db.query('SELECT * FROM tilitapahtumat',callback);
    },
    getById(id, callback){
        return db.query('SELECT * FROM tilitapahtumat WHERE tilitapahtumaid=?',[id],callback);
    },
    add(newTilitapahtuma,callback){
        return db.query('INSERT INTO tilitapahtumat(tilitapahtuma, maara, idluottotili, idpankkitili) VALUES(?,?,?,?)',
            [newTilitapahtuma.tilitapahtuma, newTilitapahtuma.maara, newTilitapahtuma.idluottotili, newTilitapahtuma.idpankkitili],callback);
    },
    update(id,newData,callback){
        return db.query('UPDATE tilitapahtumat SET tilitapahtuma=?, maara=?, idluottotili=?, idpankkitili=? WHERE tilitapahtumaid=?',
            [newData.tilitapahtuma, newData.maara, newData.idluottotili,newData.idpankkitili, id],callback
        );
    },
    delete(id,callback){
        return db.query('DELETE FROM tilitapahtumat WHERE tilitapahtumaid=?',
            [id],callback
        );
    },
    getLatest(callback){
        return db.query('SELECT * FROM tilitapahtumat ORDER BY tilitapahtumaid DESC LIMIT 10',callback);
    }
}

module.exports=tilitapahtumat;
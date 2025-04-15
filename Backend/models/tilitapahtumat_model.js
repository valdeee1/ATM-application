const db=require('../database.js');

const tilitapahtumat={
    getAll(callback){
        return db.query('SELECT * FROM tilitapahtumat',callback);
    },
    getById(id, callback){
        return db.query('SELECT * FROM tilitapahtumat WHERE tilitapahtumaid=?',[id],callback);
    },
    add(newData,callback){
        return db.query('INSERT INTO tilitapahtumat(tilitapahtuma, maara, idluottotili, idpankkitili) VALUES(?,?,?,?)',
            [newData.tilitapahtuma, newData.maara, newData.idluottotili, newData.idpankkitili],callback);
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
    getByAsiakasPankki(id, offset, callback){
        const offsetNumber = Number(offset);
        return db.query(`SELECT tilitapahtuma as tapahtuma, maara as määrä, aikaleima as aika
                        FROM tilitapahtumat t
                        LEFT JOIN pankkitili p ON t.idpankkitili = p.idpankkitili
                        LEFT JOIN luottotili l ON t.idluottotili = l.idluottotili
                        WHERE p.idasiakas = ? OR l.idasiakas = ?
                        ORDER BY aikaleima DESC
                        LIMIT ?, 10;` ,[id,id,offsetNumber],callback);
    },
    getByAsiakasLuotto(id, offset, callbaclk){
        const offsetNumber = Number(offset);
        return db.query(`SELECT tilitapahtuma as tapahtuma, maara as määrä, aikaleima as aika
                        FROM tilitapahtumat t
                        LEFT JOIN luottotili l ON t.idluottotili = l.idluottotili
                        WHERE l.idasiakas = ?
                        ORDER BY aikaleima DESC
                        LIMIT ?, 10;` ,[id,offsetNumber],callback);
    }
}

module.exports=tilitapahtumat;
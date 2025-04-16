const express = require('express');
const router = express.Router();
const tilitapahtumat = require('../models/tilitapahtumat_model');

router.get('/',function(request, response){
    tilitapahtumat.getAll(function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result);
        }
    })
});

router.get('/getByAsiakasPankki/:id/:offset',function(request, response){
    tilitapahtumat.getByAsiakasPankki(request.params.id, request.params.offset,function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result);
        }
    })
});

router.get('/getByAsiakasLuotto/:id/:offset',function(request, response){
    tilitapahtumat.getByAsiakasLuotto(request.params.id, request.params.offset, function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result);
        }
    })
});

router.get('/:id',function(request, response){
    tilitapahtumat.getById(request.params.id,function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result[0]);
        }
    })
});

router.post('/',function(request, response){
    console.log(request.body);
    const newData = {
        tilitapahtuma: request.body.tilitapahtuma,
        maara: request.body.maara,
        idluottotili: request.body.idluottotili,
        idpankkitili: request.body.idpankkitili
    };
    tilitapahtumat.add(newData, function(err, result){
        if(err){
            response.send(err);
        }
        else{
            response.json(result.affectedRows);
        }
    });
});

router.put('/:id',function(request, response){
    tilitapahtumat.update(request.params.id, request.body, function(err,result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result.affectedRows);
        }
    })
});

router.delete('/:id',function(request, response){
    tilitapahtumat.delete(request.params.id, function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result.affectedRows);
        }
    })
});


module.exports=router;
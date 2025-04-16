const express = require('express');
const router = express.Router();
const luottotili = require('../models/luottotili_model');

router.get('/',function(request, response){
    luottotili.getAll(function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result);
        }
    })
});

router.get('/:id',function(request, response){
    luottotili.getById(request.params.id,function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result[0]);
        }
    })
});

router.post('/',function(request, response){
    luottotili.add(request.body, function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result.affectedRows);
        }
    })
});

router.put('/:id',function(request, response){
    luottotili.update(request.params.id, request.body, function(err,result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result.affectedRows);
            console.log("Luottotili päivitetty onnistuneesti!");
        }
    })
});

router.delete('/:id',function(request, response){
    luottotili.delete(request.params.id, function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result.affectedRows);
        }
    })
});

router.get('/luottoraja/:id',function(request, response){
    luottotili.getLuottoraja(request.params.id,function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result[0]);
        }
    })
});


module.exports=router;
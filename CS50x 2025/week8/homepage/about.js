//These lines of code control the timing of the animations of the index.html(the homepage)
document.addEventListener('DOMContentLoaded', function(){
    let mypic = document.querySelector('#mypic');
    let introtext = document.querySelectorAll('.introtext');
    mypic.addEventListener('animationend', function() {
        for(let i = 0; i < introtext.length; i++){
            setTimeout(function(){introtext[i].classList.add("modded_typewriter");}, (i*1000));
            setTimeout(function(){introtext[i].style.visibility = "visible";}, (i*1000));
    }});

    introtext[2].addEventListener('animationend', function(){
        document.getElementById("liner").classList.add("w3-animate-opacity");
        document.getElementById("liner").style.visibility = "visible";
        document.getElementById("liner2").classList.add("w3-animate-opacity");
        document.getElementById("liner2").style.visibility = "visible";
        document.getElementById('techpics').classList.add("w3-animate-opacity");
        document.getElementById('techpics').style.visibility = "visible";
        });

    let ufpe = document.getElementById("ufpe");
    ufpe.addEventListener('click', function(){
        ufpe.style.color = "white";
        ufpe.style.textDecoration = "none";
        ufpe.innerHTML = "the Federal University of";
        document.getElementById("ufpe2").innerHTML = "Pernambuco (among the <a style='color: #4f5c55' href='https://ruf.folha.uol.com.br/2023/ranking-de-cursos/computacao/'>top 5 CS universities</a> in Brazil). And I am";
        document.getElementById("ufpe3").innerHTML = "an english fluent (CEFR: C2) seeking for oportunities to improve my skills.";
    });
});

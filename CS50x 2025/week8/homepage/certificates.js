//These lines of code control the timing of the animations of the index.html(the homepage)
document.addEventListener('DOMContentLoaded', function(){
    let mypic = document.querySelector('#mypic');
    let introtext = document.querySelectorAll('.introtext');
    mypic.addEventListener('animationend', function() {
        for(let i = 0; i < introtext.length; i++){
            setTimeout(function(){introtext[i].classList.add("modded_typewriter");}, (i*1000));
            setTimeout(function(){introtext[i].style.visibility = "visible";}, (i*1000));
    }});
});

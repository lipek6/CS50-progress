            // TODO: Add code to check answers to questions
            document.addEventListener('DOMContentLoaded', function() {

                let buttons = document.querySelectorAll('button');
                for(let i = 0; i < buttons.length; i++){
                        buttons[i].addEventListener('mouseover', function(){
                            if(!buttons[i].classList.contains('locked')){
                                buttons[i].style.backgroundColor = '#c78181';}})
                        buttons[i].addEventListener('mouseleave', function(){
                            if(!buttons[i].classList.contains('locked')){
                            buttons[i].style.backgroundColor = '#d9edff';}})}

                //When correct answer is clicked, turn it green and say it's incorrect
                let corrects = document.querySelectorAll('.correct');
                for (let i = 0; i < corrects.length; i++) {
                    corrects[i].addEventListener('click', function() {
                        corrects[i].style.backgroundColor = 'green';
                        corrects[i].classList.add('locked');
                        if (corrects[i].classList.contains('question1')) {
                            document.querySelector('#feedback1').innerHTML = 'Correto!';
                        }
                        else if (corrects[i].classList.contains('question2')) {
                            document.querySelector('#feedback2').innerHTML = 'Correto!';
                        }
                        else if (corrects[i].classList.contains('question3')) {
                            document.querySelector('#feedback3').innerHTML = 'Correto!';
                        }
                    })}

                //When incorrect answer is clicked, turn it red and say it's incorrect
                let incorrects = document.querySelectorAll('.incorrect');
                for (let i = 0; i < incorrects.length; i++) {
                    incorrects[i].addEventListener('click', function() {
                        incorrects[i].style.backgroundColor = 'red';
                        incorrects[i].classList.add('locked');
                        if (incorrects[i].classList.contains('question1')) {
                            document.querySelector('#feedback1').innerHTML = 'Incorreto :(';
                        }
                        else if (incorrects[i].classList.contains('question2')) {
                            document.querySelector('#feedback2').innerHTML = 'Incorreto :(';
                        }
                        else if (incorrects[i].classList.contains('question3')){
                            document.querySelector('#feedback3').innerHTML = 'Incorreto :(';
                        }
                    })
                }

                let answer = document.querySelector('#answer');
                let check = document.querySelector('#check');
                check.addEventListener('click', function() {

                    //Check if the answer is correct or incorrect
                    if (answer.value == 'Felipe Augusto Lira Dias') {
                        answer.style.backgroundColor = 'green';
                        document.querySelector("#feedback_free1").innerHTML = 'Correto!';
                    }
                    else {
                        answer.style.backgroundColor = 'red';
                        document.querySelector("#feedback_free1").innerHTML = 'Incorreto :(';
                    }
                })
            })

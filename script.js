// script.js
// Handles button click events for Entry and Exit

document.addEventListener('DOMContentLoaded', function() {
    document.getElementById('entryBtn').onclick = function() {
        window.location.href = 'https://www.youtube.com/';
    };
    document.getElementById('exitBtn').onclick = function() {
        window.close();
    };
});

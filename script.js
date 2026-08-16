document.addEventListener('DOMContentLoaded', () => {
  const buttons = document.querySelectorAll('button');

  buttons.forEach((button) => {
    button.addEventListener('click', () => {
      button.animate(
        [
          { transform: 'scale(1)' },
          { transform: 'scale(1.04)' },
          { transform: 'scale(1)' }
        ],
        {
          duration: 250,
          easing: 'ease-out'
        }
      );
    });
  });

  const mainTitle = document.querySelector('.hero-copy h1');
  if (mainTitle) {
    mainTitle.addEventListener('mouseenter', () => {
      mainTitle.style.transform = 'translateY(-2px)';
    });

    mainTitle.addEventListener('mouseleave', () => {
      mainTitle.style.transform = 'translateY(0)';
    });
  }
});

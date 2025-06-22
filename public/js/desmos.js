document.addEventListener('DOMContentLoaded', function() {
    // 初始化Desmos计算器
    const elt = document.getElementById('calculator');
    const calculator = Desmos.GraphingCalculator(elt, {
        keypad: true,
        expressions: true,
        settingsMenu: true,
        zoomButtons: true,
        expressionsCollapsed: false,
        language: 'zh-CN',
        backgroundColor: '#ffffff',
        colors: {
            blue: '#4285F4',
            red: '#EA4335',
            green: '#34A853',
            orange: '#FBBC05',
            purple: '#673AB7',
            black: '#212121'
        }
    });

    // 设置默认表达式
    calculator.setExpression({
        id: 'graph1',
        latex: 'y = x^2',
        color: Desmos.Colors.BLUE
    });

    calculator.setExpression({
        id: 'graph2',
        latex: 'y = \\sin(x)',
        color: Desmos.Colors.RED
    });

    // 添加参数滑动条示例
    calculator.setExpression({
        id: 'slider1',
        latex: 'a = 1',
        sliderBounds: { min: -5, max: 5, step: 0.1 }
    });
    
    calculator.setExpression({
        id: 'graph3',
        latex: 'y = a \\cdot x^2',
        color: Desmos.Colors.GREEN
    });

    // 添加极坐标示例
    calculator.setExpression({
        id: 'polar',
        latex: 'r = \\theta',
        color: Desmos.Colors.ORANGE,
        hidden: true
    });

    // 窗口大小变化时调整计算器大小
    window.addEventListener('resize', function() {
        calculator.resize();
    });
});
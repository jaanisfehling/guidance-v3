import { useContext, useEffect, useRef } from "react";
import { StateContext } from "../state-provider";

export default function MainView() {
        const state = useContext(StateContext);
        const canvasRef = useRef<HTMLCanvasElement>(null);
    
        useEffect(() => {
            const canvas = canvasRef.current;
            if (canvas) {
                const context = canvas.getContext('2d');
                if (context) {
                    context.fillStyle = "#000000";
                    context.fillRect(0, 0, context.canvas.width, context.canvas.height);
                }
            }
        }, []);
        
        return (
                <canvas ref={canvasRef} />
        )
}
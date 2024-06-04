import { useContext, useEffect, useRef } from "react";
import { StateContext } from "../state-provider";

export default function MainView() {
        const state = useContext(StateContext);
        const canvasRef = useRef<HTMLCanvasElement>(null);
    
        useEffect(() => {
            const canvas = canvasRef.current;
            if (canvas) {
                canvas.width = 400;
                canvas.height = 400;
                const ctx = canvas.getContext("2d");
                if (ctx) {
                    ctx.fillStyle = "#eeeeee";
                    ctx.fillRect(0, 0, ctx.canvas.width, ctx.canvas.height);

                    ctx.beginPath();
                    ctx.moveTo(0, 200);
                    ctx.lineTo(400, 200);
                    ctx.stroke();

                    ctx.beginPath();
                    ctx.moveTo(200, 0);
                    ctx.lineTo(200, 400);
                    ctx.stroke();
                }
            }
        }, []);

        useEffect(() => {
            if (state?.currentState) {
                
            }
        }, [state?.currentState])
        
        return (
            <div className="h-[400px] w-[400px] border-2 box-content">
                <canvas ref={canvasRef} />
            </div>
        )
}
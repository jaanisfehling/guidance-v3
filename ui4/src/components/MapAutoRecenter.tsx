import { useEffect } from "react";
import { useMap } from "react-leaflet";

export default function MapAutoRecenter({pos}: {pos: [number, number]}) {
    const map = useMap();

    useEffect(() => {
        map.setView(pos);
    }, [pos]);

    return null;
}
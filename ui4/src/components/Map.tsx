import { MapContainer, TileLayer, Marker, Popup, useMap } from 'react-leaflet'
import { StateContext } from '../state-provider';
import { useContext, useEffect, useState } from 'react';
import 'leaflet/dist/leaflet.css';
import 'leaflet/dist/leaflet';

// Fix for missing marker icon
import L from 'leaflet';
import icon from 'leaflet/dist/images/marker-icon.png';
import iconShadow from 'leaflet/dist/images/marker-shadow.png';

let DefaultIcon = L.icon({
    iconUrl: icon,
    shadowUrl: iconShadow,
    // The replaced marker is inaccurate, this is a manual fix
    iconSize: [25, 41],
    iconAnchor: [12, 41]
});

L.Marker.prototype.options.icon = DefaultIcon;


// Again fix because leaflet is shit
function MapAutoRecenter({ pos }: { pos: [number, number] }) {
    const map = useMap();

    useEffect(() => {
        map.setView(pos);
    }, [pos]);

    return null;
}


export default function Map() {
    const state = useContext(StateContext);
    const [pos, setPos] = useState<[number, number]>([0, 0]);
    const [lastUpdate, setLastUpdate] = useState(Date.now());

    // Only update the map every 1 seconds
    useEffect(() => {
        if (Date.now() - lastUpdate > 1000) {
            setPos([state?.currentState?.lat || 0, state?.currentState?.lon || 0]);
            setLastUpdate(Date.now());
            // console.log("Map updated, new position (lat, lon): ", pos);
        }
    }, [state?.currentState]);

    return (
        <MapContainer className="h-full" center={pos} zoom={10} scrollWheelZoom={false}>
            <TileLayer
                attribution='&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors'
                url="https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png"
            />
            <Marker position={pos}>
                <Popup>Current IMU location with offset</Popup>
            </Marker>
            <MapAutoRecenter pos={pos} />
        </MapContainer>
    )
}
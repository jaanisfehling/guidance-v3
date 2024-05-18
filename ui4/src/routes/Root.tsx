import { Outlet } from "react-router-dom";
import Header from "../components/Header";

export default function Root() {
  return (
    <div className="h-screen">
        <Header />
        <Outlet />
    </div>
  );
}